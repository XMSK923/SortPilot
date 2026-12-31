#pragma once

#include <QWidget>
#include <QString>
#include <QVector>

#include <functional>

#include "models/file_info.h"

class MainMenuPage : public QWidget
{
public:
    explicit MainMenuPage(QWidget *parent = nullptr);

    void setScanCompletedCallback(
        std::function<void(
            const QString&,
            const QVector<FileInfo>&
        )> callback
    );

    void notifyScanCompleted();

private:
    QString selectedFolderPath;

    std::function<void(
        const QString&,
        const QVector<FileInfo>&
    )> scanCompletedCallback;
};
