#include "ui/widgets/delete_confirmation_dialog.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

ConfirmationDialog::ConfirmationDialog(
    const QString& title,
    const QString& message,
    QWidget *parent
)
    : QDialog(parent)
{
    setWindowTitle(title);
    setObjectName("deleteConfirmationDialog");
    setModal(true);
    setFixedWidth(420);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 20);
    mainLayout->setSpacing(18);

    // Confirmation message
    auto *messageLabel = new QLabel(message);
    messageLabel->setObjectName("confirmationMessage");
    messageLabel->setWordWrap(true);

    mainLayout->addWidget(messageLabel);

    // Buttons
    auto *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    auto *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("confirmationCancelButton");

    auto *deleteButton = new QPushButton("Delete");
    deleteButton->setObjectName("confirmationDeleteButton");

    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(deleteButton);

    mainLayout->addLayout(buttonLayout);

    connect(cancelButton, &QPushButton::clicked,
            this, &QDialog::reject);

    connect(deleteButton, &QPushButton::clicked,
            this, &QDialog::accept);
}

bool ConfirmationDialog::confirm(
    QWidget *parent,
    const QString& title,
    const QString& message
)
{
    ConfirmationDialog dialog(title, message, parent);

    return dialog.exec() == QDialog::Accepted;
}