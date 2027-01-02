
#include "database/database_manager.h"

#include <QDir>
#include <QStandardPaths>
#include <QSqlError>
#include <QSqlQuery>

DatabaseManager::DatabaseManager()
{
}

DatabaseManager::~DatabaseManager()
{
    if (db.isOpen())
    {
        db.close();
    }
}

bool DatabaseManager::initialize(QString& errorMessage)
{
    // Determine the application data directory.
    const QString dataDirectory =
        QStandardPaths::writableLocation(
            QStandardPaths::AppDataLocation
        );

    if (dataDirectory.isEmpty())
    {
        errorMessage = "Could not determine the application data directory.";
        return false;
    }

    // Create the directory if it does not exist.
    QDir directory;

    if (!directory.mkpath(dataDirectory))
    {
        errorMessage = "Could not create the application data directory.";
        return false;
    }

    // Set up the SQLite connection.
    db = QSqlDatabase::addDatabase("QSQLITE", "SortPilotConnection");

    const QString databasePath =
        dataDirectory + "/sortpilot.db";

    db.setDatabaseName(databasePath);

    // Open the database.
    if (!db.open())
    {
        errorMessage =
            "Could not open the SortPilot database: " +
            db.lastError().text();

        return false;
    }

    // Enable foreign key enforcement.
    QSqlQuery foreignKeyQuery(db);

    if (!foreignKeyQuery.exec("PRAGMA foreign_keys = ON"))
    {
        errorMessage =
            "Could not enable database foreign keys: " +
            foreignKeyQuery.lastError().text();

        db.close();
        return false;
    }

    // Create the database tables.
    if (!createTables(errorMessage))
    {
        db.close();
        return false;
    }

    return true;
}

QSqlDatabase DatabaseManager::database() const
{
    return db;
}

bool DatabaseManager::createTables(QString& errorMessage)
{
    QSqlQuery query(db);

    // Store organization profiles.
    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS profiles (
            id TEXT PRIMARY KEY,
            name TEXT NOT NULL,
            description TEXT,
            is_built_in INTEGER NOT NULL DEFAULT 0
        )
    )"))
    {
        errorMessage =
            "Could not create profiles table: " +
            query.lastError().text();

        return false;
    }

    // Store the rules belonging to each profile.
    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS organization_rules (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            profile_id TEXT NOT NULL,
            name TEXT NOT NULL,
            name_keywords TEXT,
            extensions TEXT,
            enabled INTEGER NOT NULL DEFAULT 1,
            FOREIGN KEY (profile_id)
                REFERENCES profiles(id)
                ON DELETE CASCADE
        )
    )"))
    {
        errorMessage =
            "Could not create organization_rules table: " +
            query.lastError().text();

        return false;
    }

    return true;
}
