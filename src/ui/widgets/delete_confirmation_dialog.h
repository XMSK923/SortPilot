#pragma once

#include <QDialog>
#include <QString>

class ConfirmationDialog : public QDialog
{
public:
    explicit ConfirmationDialog(
        const QString& title,
        const QString& message,
        QWidget *parent = nullptr
    );

    static bool confirm(
        QWidget *parent,
        const QString& title,
        const QString& message
    );

};