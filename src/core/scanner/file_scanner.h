#pragma once

#include <QString>
#include <QVector>

#include "models/file_info.h"

class FileScanner
{
public:
    bool scanFolder(
        const QString& folderPath,
        QVector<FileInfo>& files,
        QString& errorMessage
    ) const;
};