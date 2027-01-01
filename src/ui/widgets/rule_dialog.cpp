#include "rule_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QFrame>
#include <QKeyEvent>

RuleDialog::RuleDialog(QWidget *parent)
    : QDialog(parent),
      nameInput(nullptr),
      keywordsInput(nullptr),
      extensionsInput(nullptr),
      saveButton(nullptr)
{
    setupDialog(nullptr);
}

RuleDialog::RuleDialog(
    const OrganizationRule& existingRule,
    QWidget *parent
)
    : QDialog(parent),
      nameInput(nullptr),
      keywordsInput(nullptr),
      extensionsInput(nullptr),
      saveButton(nullptr)
{
    setupDialog(&existingRule);
}

void RuleDialog::setupDialog(
    const OrganizationRule *existingRule
)
{
    const bool editing = existingRule != nullptr;

    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(440, 350);
    setObjectName("ruleDialog");

    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(1, 1, 1, 1);

    auto *mainLayout = new QVBoxLayout();
    mainLayout->setContentsMargins(22, 18, 22, 22);
    mainLayout->setSpacing(12);

    // Dialog header
    auto *titleLayout = new QHBoxLayout();

    auto *title = new QLabel(
        editing ? "Edit Rule" : "Add Rule"
    );
    title->setObjectName("ruleDialogTitle");

    auto *closeButton = new QPushButton("×");
    closeButton->setObjectName("ruleDialogCloseButton");
    closeButton->setFixedSize(30, 30);
    closeButton->setCursor(Qt::PointingHandCursor);

    titleLayout->addWidget(title);
    titleLayout->addStretch();
    titleLayout->addWidget(closeButton);

    mainLayout->addLayout(titleLayout);

    // Rule name
    auto *nameLabel = new QLabel("Rule name *");
    nameLabel->setObjectName("ruleDialogLabel");

    nameInput = new QLineEdit();
    nameInput->setObjectName("ruleDialogInput");
    nameInput->setPlaceholderText("e.g. Documents");
    nameInput->setMaxLength(80);
    nameInput->installEventFilter(this);

    mainLayout->addWidget(nameLabel);
    mainLayout->addWidget(nameInput);

    // Filename keywords
    auto *keywordsLabel = new QLabel("Filename keywords");
    keywordsLabel->setObjectName("ruleDialogLabel");

    keywordsInput = new QLineEdit();
    keywordsInput->setObjectName("ruleDialogInput");
    keywordsInput->setPlaceholderText(
        "e.g. report, invoice, notes"
    );
    keywordsInput->installEventFilter(this);

    mainLayout->addWidget(keywordsLabel);
    mainLayout->addWidget(keywordsInput);

    // File extensions
    auto *extensionsLabel = new QLabel("File extensions");
    extensionsLabel->setObjectName("ruleDialogLabel");

    extensionsInput = new QLineEdit();
    extensionsInput->setObjectName("ruleDialogInput");
    extensionsInput->setPlaceholderText(
        "e.g. pdf, docx, txt"
    );
    extensionsInput->installEventFilter(this);

    mainLayout->addWidget(extensionsLabel);
    mainLayout->addWidget(extensionsInput);

    // Populate fields when editing
    if (editing)
    {
        nameInput->setText(existingRule->name);
        keywordsInput->setText(
            existingRule->nameKeywords.join(", ")
        );
        extensionsInput->setText(
            existingRule->extensions.join(", ")
        );
    }

    mainLayout->addStretch();

    // Dialog actions
    auto *actionsLayout = new QHBoxLayout();
    actionsLayout->addStretch();

    auto *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("secondaryButton");
    cancelButton->setAutoDefault(false);
    cancelButton->setDefault(false);

    saveButton = new QPushButton(
        editing ? "Save Changes" : "Add Rule"
    );
    saveButton->setObjectName("primaryButton");
    connect(nameInput, &QLineEdit::returnPressed,
            saveButton, &QPushButton::click);

    connect(keywordsInput, &QLineEdit::returnPressed,
            saveButton, &QPushButton::click);

    connect(extensionsInput, &QLineEdit::returnPressed,
            saveButton, &QPushButton::click);

    saveButton->setAutoDefault(false);
    saveButton->setDefault(false);
    actionsLayout->addWidget(cancelButton);
    actionsLayout->addWidget(saveButton);

    mainLayout->addLayout(actionsLayout);

    auto *surface = new QFrame();
    surface->setObjectName("ruleDialogSurface");
    surface->setLayout(mainLayout);

    outerLayout->addWidget(surface);

    // Button connections
    connect(
        closeButton,
        &QPushButton::clicked,
        this,
        &QDialog::reject
    );

    connect(
        cancelButton,
        &QPushButton::clicked,
        this,
        &QDialog::reject
    );

    connect(saveButton, &QPushButton::clicked, this, [this]()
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

bool RuleDialog::eventFilter(QObject *watched, QEvent *event)
{
    if (
        (watched == nameInput ||
         watched == keywordsInput ||
         watched == extensionsInput) &&
        event->type() == QEvent::KeyPress
    )
    {
        auto *keyEvent = static_cast<QKeyEvent *>(event);

        if (
            keyEvent->key() == Qt::Key_Return ||
            keyEvent->key() == Qt::Key_Enter
        )
        {
            saveButton->click();
            return true;
        }
    }

    return QDialog::eventFilter(watched, event);
}

OrganizationRule RuleDialog::rule() const
{
    OrganizationRule newRule;

    newRule.name = nameInput->text().trimmed();

    // Parse filename keywords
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

    // Parse file extensions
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