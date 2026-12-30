
#pragma once

#include <QWidget>
#include <QString>

#include <functional>

class MainMenuPage : public QWidget
{
public:
    explicit MainMenuPage(QWidget *parent = nullptr);

    void setScanCompletedCallback(
        std::function<void(const QString&)> callback);

    void notifyScanCompleted();

private:
    QString selectedFolderPath;

    std::function<void(const QString&)> scanCompletedCallback;
};

