#include "core/rules/rules_engine.h"

QVector<OrganizationRule> RulesEngine::findMatchingRules(
    const FileInfo& file,
    const QVector<OrganizationRule>& rules
) const
{
    QVector<OrganizationRule> matchingRules;

    const QString fileName = file.name.toLower();
    QString fileExtension = file.extension.trimmed().toLower();

    if (!fileExtension.isEmpty() && !fileExtension.startsWith('.'))
    {
        fileExtension.prepend('.');
    }

    for (const OrganizationRule& rule : rules)
    {
        // Ignore disabled rules.
        if (!rule.enabled)
        {
            continue;
        }

        bool matchesName = false;
        bool matchesExtension = false;

        // Check filename keywords.
        for (const QString& keyword : rule.nameKeywords)
        {
            const QString normalizedKeyword = keyword.trimmed();

            if (!normalizedKeyword.isEmpty() &&
                fileName.contains(normalizedKeyword, Qt::CaseInsensitive))
            {
                matchesName = true;
                break;
            }
        }

        // Check file extensions.
        for (const QString& extension : rule.extensions)
        {
            QString normalizedExtension =
                extension.trimmed().toLower();

            if (!normalizedExtension.isEmpty() &&
                !normalizedExtension.startsWith('.'))
            {
                normalizedExtension.prepend('.');
            }

            if (!normalizedExtension.isEmpty() &&
                fileExtension == normalizedExtension)
            {
                matchesExtension = true;
                break;
            }
        }

        // Either condition is sufficient.
        if (matchesName || matchesExtension)
        {
            matchingRules.append(rule);
        }
    }

    return matchingRules;
}