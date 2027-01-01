#include "rule_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

RuleDialog::RuleDialog(QWidget *parent)
    : QDialog(parent),
      nameInput(nullptr),
      keywordsInput(nullptr),
      extensionsInput(nullptr)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(440, 350);
    setObjectName("ruleDialog");

    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(1, 1, 1, 1);

    auto *mainLayout = new QVBoxLayout();
    mainLayout->setContentsMargins(22, 18, 22, 22);
    mainLayout->setSpacing(12);

    auto *titleLayout = new QHBoxLayout();

    auto *title = new QLabel("Add Rule");
    title->setObjectName("ruleDialogTitle");

    auto *closeButton = new QPushButton("×");
    closeButton->setObjectName("ruleDialogCloseButton");
    closeButton->setFixedSize(30, 30);
    closeButton->setCursor(Qt::PointingHandCursor);

    titleLayout->addWidget(title);
    titleLayout->addStretch();
    titleLayout->addWidget(closeButton);

    mainLayout->addLayout(titleLayout);

    auto *nameLabel = new QLabel("Rule name *");
    nameLabel->setObjectName("ruleDialogLabel");

    nameInput = new QLineEdit();
    nameInput->setObjectName("ruleDialogInput");
    nameInput->setPlaceholderText("e.g. Documents");
    nameInput->setMaxLength(80);

    mainLayout->addWidget(nameLabel);
    mainLayout->addWidget(nameInput);

    auto *keywordsLabel = new QLabel("Filename keywords");
    keywordsLabel->setObjectName("ruleDialogLabel");

    keywordsInput = new QLineEdit();
    keywordsInput->setObjectName("ruleDialogInput");
    keywordsInput->setPlaceholderText(
        "e.g. report, invoice, notes"
    );

    mainLayout->addWidget(keywordsLabel);
    mainLayout->addWidget(keywordsInput);

    auto *extensionsLabel = new QLabel("File extensions");
    extensionsLabel->setObjectName("ruleDialogLabel");

    extensionsInput = new QLineEdit();
    extensionsInput->setObjectName("ruleDialogInput");
    extensionsInput->setPlaceholderText(
        "e.g. pdf, docx, txt"
    );

    mainLayout->addWidget(extensionsLabel);
    mainLayout->addWidget(extensionsInput);

    mainLayout->addStretch();

    auto *actionsLayout = new QHBoxLayout();
    actionsLayout->addStretch();

    auto *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("secondaryButton");

    auto *createButton = new QPushButton("Add Rule");
    createButton->setObjectName("primaryButton");

    actionsLayout->addWidget(cancelButton);
    actionsLayout->addWidget(createButton);

    mainLayout->addLayout(actionsLayout);

    auto *surface = new QFrame();
    surface->setObjectName("ruleDialogSurface");
    surface->setLayout(mainLayout);

    outerLayout->addWidget(surface);

    connect(closeButton, &QPushButton::clicked,
            this, &QDialog::reject);

    connect(cancelButton, &QPushButton::clicked,
            this, &QDialog::reject);

    connect(createButton, &QPushButton::clicked, this, [this]()
    {
        const QStringList keywords =
            keywordsInput->text().split(',', Qt::SkipEmptyParts);

        const QStringList extensions =
            extensionsInput->text().split(',', Qt::SkipEmptyParts);

        bool hasKeyword = false;
        bool hasExtension = false;

        for (const QString& keyword : keywords)
        {
            if (!keyword.trimmed().isEmpty())
            {
                hasKeyword = true;
                break;
            }
        }

        for (const QString& extension : extensions)
        {
            if (!extension.trimmed().isEmpty())
            {
                hasExtension = true;
                break;
            }
        }

        if (nameInput->text().trimmed().isEmpty())
        {
            nameInput->setFocus();
            return;
        }

        if (!hasKeyword && !hasExtension)
        {
            keywordsInput->setFocus();
            return;
        }

        accept();
    });

    nameInput->setFocus();
}

OrganizationRule RuleDialog::rule() const
{
    OrganizationRule newRule;

    newRule.name = nameInput->text().trimmed();

    const QStringList keywords =
        keywordsInput->text().split(',', Qt::SkipEmptyParts);

    for (const QString& keyword : keywords)
    {
        const QString cleaned = keyword.trimmed();

        if (!cleaned.isEmpty())
        {
            newRule.nameKeywords.append(cleaned);
        }
    }

    const QStringList extensions =
        extensionsInput->text().split(',', Qt::SkipEmptyParts);

    for (const QString& extension : extensions)
    {
        QString cleaned = extension.trimmed().toLower();

        if (!cleaned.isEmpty())
        {
            if (!cleaned.startsWith('.'))
            {
                cleaned.prepend('.');
            }

            newRule.extensions.append(cleaned);
        }
    }

    return newRule;
}