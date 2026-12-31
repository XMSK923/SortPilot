
#pragma once

#include <QVector>

#include "models/organization_profile.h"

class BuiltInProfiles
{
public:
    static QVector<OrganizationProfile> getAll();
};
