#pragma once

#include <QWidget>
#include <QString>
#include <QVector>

#include <functional>

#include "models/file_info.h"

class QLabel;
class QPushButton;
class QProgressBar;
class QThread;
class QTimer;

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

    void setRulesPageCallback(std::function<void()> callback);

private:
    void startScan();
    void finishScan(
        bool success,
        const QVector<FileInfo>& files,
        const QString& errorMessage
    );

    QString selectedFolderPath;

    QLabel *selectedFolderLabel = nullptr;
    QLabel *scanStatusLabel = nullptr;

    QPushButton *scanTestButton = nullptr;
    QProgressBar *scanProgressBar = nullptr;

    QThread *scanThread = nullptr;

    QTimer *scanAnimationTimer = nullptr;
    int scanAnimationValue = 0;

    std::function<void(
        const QString&,
        const QVector<FileInfo>&
    )> scanCompletedCallback;

    std::function<void()> rulesPageCallback;
};
