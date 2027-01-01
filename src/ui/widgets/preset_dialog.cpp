
#include "preset_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QFrame>

PresetDialog::PresetDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setObjectName("presetDialog");

    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    auto *surface = new QFrame(this);
    surface->setObjectName("presetDialogSurface");

    outerLayout->addWidget(surface);

    auto *mainLayout = new QVBoxLayout(surface);
    mainLayout->setContentsMargins(22, 18, 22, 22);
    mainLayout->setSpacing(16);

    // Custom header
    auto *headerLayout = new QHBoxLayout();

    auto *title = new QLabel("Create Preset");
    title->setObjectName("presetDialogTitle");

    auto *closeButton = new QPushButton("×");
    closeButton->setObjectName("presetDialogCloseButton");
    closeButton->setFixedSize(30, 30);
    closeButton->setCursor(Qt::PointingHandCursor);

    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(closeButton);

    mainLayout->addLayout(headerLayout);

    // Preset name
    auto *nameLabel = new QLabel("Preset name *");
    nameLabel->setObjectName("presetDialogLabel");

    nameInput = new QLineEdit();
    nameInput->setObjectName("presetDialogInput");
    nameInput->setPlaceholderText("Enter a preset name...");
    nameInput->setMaxLength(80);

    mainLayout->addWidget(nameLabel);
    mainLayout->addWidget(nameInput);

    // Optional description
    auto *descriptionLabel = new QLabel("Description (optional)");
    descriptionLabel->setObjectName("presetDialogLabel");

    descriptionInput = new QTextEdit();
    descriptionInput->setObjectName("presetDialogDescription");
    descriptionInput->setPlaceholderText(
        "Briefly describe what this preset is for..."
    );
    descriptionInput->setFixedHeight(85);

    mainLayout->addWidget(descriptionLabel);
    mainLayout->addWidget(descriptionInput);

    mainLayout->addStretch();

    // Actions
    auto *actionsLayout = new QHBoxLayout();
    actionsLayout->addStretch();

    auto *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("secondaryButton");

    auto *createButton = new QPushButton("Create Preset");
    createButton->setObjectName("primaryButton");

    actionsLayout->addWidget(cancelButton);
    actionsLayout->addWidget(createButton);

    mainLayout->addLayout(actionsLayout);

    connect(closeButton, &QPushButton::clicked,
            this, &QDialog::reject);

    connect(cancelButton, &QPushButton::clicked,
            this, &QDialog::reject);

    connect(createButton, &QPushButton::clicked, this, [this]()
    {
        if (nameInput->text().trimmed().isEmpty())
        {
            nameInput->setFocus();
            return;
        }

        accept();
    });

    nameInput->setFocus();
}

QString PresetDialog::presetName() const
{
    return nameInput->text().trimmed();
}

QString PresetDialog::presetDescription() const
{
    return descriptionInput->toPlainText().trimmed();
}
