
#include "profiles/profile_repository.h"

#include "database/database_manager.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace
{
    // Convert a QStringList into JSON text for SQLite storage.
    QString serializeStringList(const QStringList& values)
    {
        QJsonArray array;

        for (const QString& value : values)
        {
            array.append(value);
        }

        return QString::fromUtf8(
            QJsonDocument(array).toJson(QJsonDocument::Compact)
        );
    }

    // Convert JSON text retrieved from SQLite back into a QStringList.
    QStringList deserializeStringList(const QString& jsonText)
    {
        QStringList values;

        const QJsonDocument document =
            QJsonDocument::fromJson(jsonText.toUtf8());

        if (!document.isArray())
        {
            return values;
        }

        for (const QJsonValue& value : document.array())
        {
            if (value.isString())
            {
                values.append(value.toString());
            }
        }

        return values;
    }

    // Insert all rules belonging to a profile.
    bool insertRules(
        QSqlDatabase& database,
        const OrganizationProfile& profile,
        QString& errorMessage
    )
    {
        QSqlQuery query(database);

        query.prepare(R"(
            INSERT INTO organization_rules (
                profile_id,
                name,
                name_keywords,
                extensions,
                enabled
            )
            VALUES (?, ?, ?, ?, ?)
        )");

        for (const OrganizationRule& rule : profile.rules)
        {
            query.bindValue(0, profile.id);
            query.bindValue(1, rule.name);
            query.bindValue(2, serializeStringList(rule.nameKeywords));
            query.bindValue(3, serializeStringList(rule.extensions));
            query.bindValue(4, rule.enabled ? 1 : 0);

            if (!query.exec())
            {
                errorMessage =
                    "Could not insert organization rule: " +
                    query.lastError().text();

                return false;
            }
        }

        return true;
    }
}

ProfileRepository::ProfileRepository(DatabaseManager& databaseManager)
    : databaseManager(databaseManager)
{
}

QVector<OrganizationProfile> ProfileRepository::getAllProfiles() const
{
    QVector<OrganizationProfile> profiles;

    QSqlDatabase database = databaseManager.database();

    if (!database.isOpen())
    {
        return profiles;
    }

    QSqlQuery profileQuery(database);

    if (!profileQuery.exec(R"(
        SELECT id, name, description, is_built_in
        FROM profiles
    )"))
    {
        return profiles;
    }

    while (profileQuery.next())
    {
        OrganizationProfile profile;

        profile.id = profileQuery.value(0).toString();
        profile.name = profileQuery.value(1).toString();
        profile.description = profileQuery.value(2).toString();
        profile.isBuiltIn = profileQuery.value(3).toBool();

        QSqlQuery ruleQuery(database);

        ruleQuery.prepare(R"(
            SELECT name, name_keywords, extensions, enabled
            FROM organization_rules
            WHERE profile_id = ?
        )");

        ruleQuery.addBindValue(profile.id);

        if (!ruleQuery.exec())
        {
            continue;
        }

        while (ruleQuery.next())
        {
            OrganizationRule rule;

            rule.name = ruleQuery.value(0).toString();

            rule.nameKeywords = deserializeStringList(
                ruleQuery.value(1).toString()
            );

            rule.extensions = deserializeStringList(
                ruleQuery.value(2).toString()
            );

            rule.enabled = ruleQuery.value(3).toBool();

            profile.rules.append(rule);
        }

        profiles.append(profile);
    }

    return profiles;
}

bool ProfileRepository::insertProfile(
    const OrganizationProfile& profile,
    QString& errorMessage
)
{
    QSqlDatabase database = databaseManager.database();

    if (!database.isOpen())
    {
        errorMessage = "The database is not open.";
        return false;
    }

    if (!database.transaction())
    {
        errorMessage =
            "Could not start database transaction: " +
            database.lastError().text();

        return false;
    }

    QSqlQuery query(database);

    query.prepare(R"(
        INSERT INTO profiles (id, name, description, is_built_in)
        VALUES (?, ?, ?, ?)
    )");

    query.addBindValue(profile.id);
    query.addBindValue(profile.name);
    query.addBindValue(profile.description);
    query.addBindValue(profile.isBuiltIn ? 1 : 0);

    if (!query.exec())
    {
        errorMessage =
            "Could not insert profile: " +
            query.lastError().text();

        database.rollback();
        return false;
    }

    if (!insertRules(database, profile, errorMessage))
    {
        database.rollback();
        return false;
    }

    if (!database.commit())
    {
        errorMessage =
            "Could not save profile transaction: " +
            database.lastError().text();

        database.rollback();
        return false;
    }

    return true;
}

bool ProfileRepository::updateProfile(
    const OrganizationProfile& profile,
    QString& errorMessage
)
{
    QSqlDatabase database = databaseManager.database();

    if (!database.isOpen())
    {
        errorMessage = "The database is not open.";
        return false;
    }

    if (!database.transaction())
    {
        errorMessage =
            "Could not start database transaction: " +
            database.lastError().text();

        return false;
    }

    QSqlQuery query(database);

    query.prepare(R"(
        UPDATE profiles
        SET name = ?, description = ?, is_built_in = ?
        WHERE id = ?
    )");

    query.addBindValue(profile.name);
    query.addBindValue(profile.description);
    query.addBindValue(profile.isBuiltIn ? 1 : 0);
    query.addBindValue(profile.id);

    if (!query.exec())
    {
        errorMessage =
            "Could not update profile: " +
            query.lastError().text();

        database.rollback();
        return false;
    }

    if (query.numRowsAffected() == 0)
    {
        errorMessage = "The profile does not exist.";

        database.rollback();
        return false;
    }

    // Replace the profile's existing rules.
    QSqlQuery deleteQuery(database);

    deleteQuery.prepare(
        "DELETE FROM organization_rules WHERE profile_id = ?"
    );

    deleteQuery.addBindValue(profile.id);

    if (!deleteQuery.exec())
    {
        errorMessage =
            "Could not replace existing rules: " +
            deleteQuery.lastError().text();

        database.rollback();
        return false;
    }

    if (!insertRules(database, profile, errorMessage))
    {
        database.rollback();
        return false;
    }

    if (!database.commit())
    {
        errorMessage =
            "Could not save profile changes: " +
            database.lastError().text();

        database.rollback();
        return false;
    }

    return true;
}

bool ProfileRepository::deleteProfile(
    const QString& profileId,
    QString& errorMessage
)
{
    QSqlDatabase database = databaseManager.database();

    if (!database.isOpen())
    {
        errorMessage = "The database is not open.";
        return false;
    }

    QSqlQuery query(database);

    query.prepare("DELETE FROM profiles WHERE id = ?");
    query.addBindValue(profileId);

    if (!query.exec())
    {
        errorMessage =
            "Could not delete profile: " +
            query.lastError().text();

        return false;
    }

    if (query.numRowsAffected() == 0)
    {
        errorMessage = "The profile does not exist.";
        return false;
    }

    return true;
}
