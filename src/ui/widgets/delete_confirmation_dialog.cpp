#include "ui/widgets/delete_confirmation_dialog.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QVBoxLayout>
#include <QKeyEvent>
#include <QShortcut>
#include <QKeySequence>

ConfirmationDialog::ConfirmationDialog(
    const QString& title,
    const QString& message,
    QWidget *parent
)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(440, 190);
    setObjectName("deleteConfirmationDialog");
    setModal(true);

    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(1, 1, 1, 1);

    auto *mainLayout = new QVBoxLayout();
    mainLayout->setContentsMargins(22, 18, 22, 22);
    mainLayout->setSpacing(16);

    // Dialog header
    auto *headerLayout = new QHBoxLayout();

    auto *titleLabel = new QLabel(title);
    titleLabel->setObjectName("confirmationTitle");

    auto *closeButton = new QPushButton("×");
    closeButton->setObjectName("confirmationCloseButton");
    closeButton->setFixedSize(30, 30);
    closeButton->setCursor(Qt::PointingHandCursor);

    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(closeButton);

    mainLayout->addLayout(headerLayout);

    // Confirmation message
    auto *messageLabel = new QLabel(message);
    messageLabel->setObjectName("confirmationMessage");
    messageLabel->setWordWrap(true);

    mainLayout->addWidget(messageLabel);

    mainLayout->addStretch();

    // Dialog actions
    auto *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    auto *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("secondaryButton");

    auto *deleteButton = new QPushButton("Delete");
    deleteButton->setObjectName("confirmationDeleteButton");
    deleteButton->setAutoDefault(true);
    deleteButton->setDefault(true);
    deleteButton->setFocus();
    deleteButton->installEventFilter(this);

    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(deleteButton);

    mainLayout->addLayout(buttonLayout);

    auto *surface = new QFrame();
    surface->setObjectName("confirmationDialogSurface");
    surface->setLayout(mainLayout);

    outerLayout->addWidget(surface);

    // Enter confirms deletion, regardless of which widget has focus.
    auto *enterShortcut = new QShortcut(
        QKeySequence(Qt::Key_Return),
        this
    );

    enterShortcut->setContext(Qt::WindowShortcut);

    connect(
        enterShortcut,
        &QShortcut::activated,
        deleteButton,
        &QPushButton::click
    );

    // Numpad Enter also confirms deletion.
    auto *numpadEnterShortcut = new QShortcut(
        QKeySequence(Qt::Key_Enter),
        this
    );

    numpadEnterShortcut->setContext(Qt::WindowShortcut);

    // Button connections
    connect(closeButton, &QPushButton::clicked,
            this, &QDialog::reject);

    connect(cancelButton, &QPushButton::clicked,
            this, &QDialog::reject);

    connect(deleteButton, &QPushButton::clicked,
            this, &QDialog::accept);
    
    connect(
        numpadEnterShortcut,
        &QShortcut::activated,
        deleteButton,
        &QPushButton::click
    );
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

