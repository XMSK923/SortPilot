#pragma once

#include <QObject>
#include <QString>
#include <QVector>

#include "models/file_info.h"

class ScanWorker : public QObject
{
    Q_OBJECT

public:
    explicit ScanWorker(const QString& folderPath);

public slots:
    void run();

signals:
    void finished(
        bool success,
        const QVector<FileInfo>& files,
        const QString& errorMessage
    );

private:
    QString folderPath;
};