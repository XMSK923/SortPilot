#pragma once

#include <QString>
#include <QVector>

#include "models/organization_rule.h"

struct OrganizationProfile
{
    QString id;
    QString name;
    QString description;

    QVector<OrganizationRule> rules;

    bool isBuiltIn = false;
};