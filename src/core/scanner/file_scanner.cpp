#include "file_scanner.h"

#include <QDir>
#include <QFileInfo>
#include <QDirIterator>

bool FileScanner::scanFolder(
    const QString& folderPath,
    QVector<FileInfo>& files,
    QString& errorMessage
) const
{
    files.clear();
    errorMessage.clear();

    // Validate the selected folder.
    QDir directory(folderPath);

    if (!directory.exists())
    {
        errorMessage = "The selected folder does not exist.";
        return false;
    }

    // Iterate through files in the selected folder only.
    QDirIterator iterator(
        folderPath,
        QDir::Files | QDir::NoDotAndDotDot,
        QDirIterator::NoIteratorFlags
    );

    while (iterator.hasNext())
    {
        iterator.next();

        QFileInfo file = iterator.fileInfo();

        FileInfo info;

        info.name = file.fileName();
        info.extension = file.suffix();
        info.absolutePath = file.absoluteFilePath();
        info.relativePath = directory.relativeFilePath(
            file.absoluteFilePath()
        );

        info.size = file.size();
        info.createdAt = file.birthTime();
        info.modifiedAt = file.lastModified();
        info.isDirectory = false;

        files.append(info);
    }

    return true;
}