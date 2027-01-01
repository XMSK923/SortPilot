#pragma once

#include <QDialog>
#include <QString>

#include "models/organization_rule.h"

class QLineEdit;
class QPushButton;
class QEvent;
class QObject;

class RuleDialog : public QDialog
{
public:
    explicit RuleDialog(QWidget *parent = nullptr);
    RuleDialog(
        const OrganizationRule& existingRule,
        QWidget *parent = nullptr
    );

    OrganizationRule rule() const;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void setupDialog(const OrganizationRule *existingRule);

    QLineEdit *nameInput;
    QLineEdit *keywordsInput;
    QLineEdit *extensionsInput;
    QPushButton *saveButton;
};