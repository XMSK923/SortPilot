#pragma once

#include <QString>
#include <QDateTime>
#include <QFileInfo>
#include <QMetaType>

struct FileInfo
{
    QString name;
    QString extension;
    QString absolutePath;
    QString relativePath;

    qint64 size = 0;

    QDateTime createdAt;
    QDateTime modifiedAt;

    bool isDirectory = false;
};

Q_DECLARE_METATYPE(FileInfo)