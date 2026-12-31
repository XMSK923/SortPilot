#pragma once

#include <QVector>

#include "models/file_info.h"
#include "models/organization_rule.h"

class RulesEngine
{
public:
    QVector<OrganizationRule> findMatchingRules(
        const FileInfo& file,
        const QVector<OrganizationRule>& rules
    ) const;
};