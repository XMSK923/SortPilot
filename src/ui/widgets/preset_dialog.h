#pragma once

#include <QDialog>
#include <QString>

#include "models/organization_profile.h"

class QLineEdit;
class QTextEdit;

class PresetDialog : public QDialog
{
public:
    explicit PresetDialog(QWidget *parent = nullptr);

    PresetDialog(
        const OrganizationProfile& existingProfile,
        QWidget *parent = nullptr
    );

    QString presetName() const;
    QString presetDescription() const;

private:
    void setupDialog(
        const OrganizationProfile *existingProfile
    );

    QLineEdit *nameInput;
    QTextEdit *descriptionInput;
};