#include "scan_worker.h"

#include "core/scanner/file_scanner.h"

#include <QDebug>
#include <QThread>

ScanWorker::ScanWorker(const QString& folderPath)
    : folderPath(folderPath)
{
}

void ScanWorker::run()
{
    qDebug() << "Worker thread:" << QThread::currentThread();
    FileScanner scanner;

    QVector<FileInfo> scannedFiles;
    QString errorMessage;

    const bool success = scanner.scanFolder(
        folderPath,
        scannedFiles,
        errorMessage
    );

    emit finished(
        success,
        scannedFiles,
        errorMessage
    );
}