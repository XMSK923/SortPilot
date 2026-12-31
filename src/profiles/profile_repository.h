#pragma once

#include <QVector>
#include <QString>

#include "models/organization_profile.h"

class DatabaseManager;

class ProfileRepository
{
public:
    explicit ProfileRepository(DatabaseManager& databaseManager);

    QVector<OrganizationProfile> getAllProfiles() const;

    bool insertProfile(
        const OrganizationProfile& profile,
        QString& errorMessage
    );

    bool updateProfile(
        const OrganizationProfile& profile,
        QString& errorMessage
    );

    bool deleteProfile(
        const QString& profileId,
        QString& errorMessage
    );

private:
    DatabaseManager& databaseManager;
};