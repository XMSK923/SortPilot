#pragma once

#include <QString>
#include <QStringList>

class ExtensionRules
{
public:
    static QStringList getAllExtensions();

    static bool isKnownExtension(const QString& extension);
};