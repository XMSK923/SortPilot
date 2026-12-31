#pragma once

#include <QWidget>
#include <QString>
#include <QVector>

#include "models/file_info.h"

class QLabel;
class QVBoxLayout;

class OrganizationPage : public QWidget
{
public:
    explicit OrganizationPage(QWidget *parent = nullptr);

    void setFolderPath(const QString& folderPath);

    void setScannedFiles(const QVector<FileInfo>& files);

private:
    QLabel *folderPathLabel;
    QLabel *scanCountLabel;

    QVBoxLayout *treeLayout;
};
