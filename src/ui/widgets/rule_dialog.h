#pragma once

#include <QDialog>
#include <QString>

#include "models/organization_rule.h"

class QLineEdit;
class QTextEdit;

class RuleDialog : public QDialog
{
public:
    explicit RuleDialog(QWidget *parent = nullptr);

    OrganizationRule rule() const;

private:
    QLineEdit *nameInput;
    QLineEdit *keywordsInput;
    QLineEdit *extensionsInput;
};