
#pragma once

#include <QVector>
#include <QString>

#include "models/organization_profile.h"
#include "profiles/profile_repository.h"

class ProfileService
{
public:
    explicit ProfileService(ProfileRepository& repository);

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

private:
    ProfileRepository& repository;
};
