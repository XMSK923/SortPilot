#pragma once

#include <QWidget>
#include <QString>

class QLabel;

class OrganizationPage : public QWidget
{
public:
    explicit OrganizationPage(QWidget *parent = nullptr);

    void setFolderPath(const QString& folderPath);

private:
    QLabel *folderPathLabel;
};
