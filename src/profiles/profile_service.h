#pragma once

#include <QVector>
#include <QString>

#include "models/organization_profile.h"

class ProfileService
{
public:
    QVector<OrganizationProfile> getAllProfiles() const;

    bool createProfile(
        const OrganizationProfile& profile,
        QString& errorMessage
    );

    bool updateProfile(
        const OrganizationProfile& profile,
        QString& errorMessage
    );

    bool duplicateProfile(
        const QString& profileId,
        QString& errorMessage
    );

    bool deleteProfile(
        const QString& profileId,
        QString& errorMessage
    );
};