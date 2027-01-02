
#include "profiles/profile_service.h"

#include "profiles/built_in_profiles.h"

#include <QUuid>

ProfileService::ProfileService(ProfileRepository& repository)
    : repository(repository)
{
}

QVector<OrganizationProfile> ProfileService::getAllProfiles() const
{
    // Start with the built-in presets.
    QVector<OrganizationProfile> profiles =
        BuiltInProfiles::getAll();

    // Add custom presets stored in the database.
    const QVector<OrganizationProfile> customProfiles =
        repository.getAllProfiles();

    for (const OrganizationProfile& profile : customProfiles)
    {
        profiles.append(profile);
    }

    return profiles;
}

bool ProfileService::createProfile(
    const OrganizationProfile& profile,
    QString& errorMessage
)
{
    if (profile.id.isEmpty())
    {
        errorMessage = "Profile ID cannot be empty.";
        return false;
    }

    if (profile.name.trimmed().isEmpty())
    {
        errorMessage = "Profile name cannot be empty.";
        return false;
    }

    if (profile.isBuiltIn)
    {
        errorMessage = "New custom profiles cannot be marked as built-in.";
        return false;
    }

    return repository.insertProfile(profile, errorMessage);
}

bool ProfileService::updateProfile(
    const OrganizationProfile& profile,
    QString& errorMessage
)
{
    if (profile.id.isEmpty())
    {
        errorMessage = "Profile ID cannot be empty.";
        return false;
    }

    if (profile.name.trimmed().isEmpty())
    {
        errorMessage = "Profile name cannot be empty.";
        return false;
    }

    // Built-in profiles cannot be modified.
    const QVector<OrganizationProfile> builtInProfiles =
        BuiltInProfiles::getAll();

    for (const OrganizationProfile& existing : builtInProfiles)
    {
        if (existing.id == profile.id)
        {
            errorMessage = "Built-in profiles cannot be modified.";
            return false;
        }
    }

    return repository.updateProfile(profile, errorMessage);
}

bool ProfileService::duplicateProfile(
    const QString& profileId,
    QString& errorMessage
)
{
    // Search both built-in and custom presets.
    const QVector<OrganizationProfile> profiles =
        getAllProfiles();

    for (const OrganizationProfile& existing : profiles)
    {
        if (existing.id == profileId)
        {
            OrganizationProfile duplicate = existing;

            duplicate.id =
                QUuid::createUuid().toString(QUuid::WithoutBraces);

            duplicate.name += " (Copy)";
            duplicate.isBuiltIn = false;

            return repository.insertProfile(duplicate, errorMessage);
        }
    }

    errorMessage = "The profile to duplicate could not be found.";
    return false;
}

bool ProfileService::deleteProfile(
    const QString& profileId,
    QString& errorMessage
)
{
    // Built-in profiles cannot be deleted.
    const QVector<OrganizationProfile> builtInProfiles =
        BuiltInProfiles::getAll();

    for (const OrganizationProfile& profile : builtInProfiles)
    {
        if (profile.id == profileId)
        {
            errorMessage = "Built-in profiles cannot be deleted.";
            return false;
        }
    }

    return repository.deleteProfile(profileId, errorMessage);
}
