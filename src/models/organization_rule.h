#pragma once

#include <QString>
#include <QStringList>

struct OrganizationRule
{
    QString name;
    QStringList nameKeywords;
    QStringList extensions;

    bool enabled = true;
};