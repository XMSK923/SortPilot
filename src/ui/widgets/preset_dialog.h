
#pragma once

#include <QDialog>
#include <QString>

class QLineEdit;
class QTextEdit;

class PresetDialog : public QDialog
{
public:
    explicit PresetDialog(QWidget *parent = nullptr);

    QString presetName() const;
    QString presetDescription() const;

private:
    QLineEdit *nameInput;
    QTextEdit *descriptionInput;
};
