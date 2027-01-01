
#include "rules_page.h"
#include "ui/widgets/preset_dialog.h"
#include "ui/widgets/rule_dialog.h"

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QListWidgetItem>
#include <QStringList>
#include <QInputDialog>
#include <QUuid>

#include "profiles/built_in_profiles.h"

RulesPage::RulesPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("rulesPage");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 25, 30, 25);
    mainLayout->setSpacing(20);

    // Page header
    auto *headerLayout = new QHBoxLayout();
    auto *titleLayout = new QVBoxLayout();

    titleLayout->setSpacing(5);

    auto *title = new QLabel("Rules & Grouping");
    title->setObjectName("rulesPageTitle");

    auto *description = new QLabel(
        "Manage your organization presets and file sorting rules."
    );
    description->setObjectName("rulesPageDescription");

    titleLayout->addWidget(title);
    titleLayout->addWidget(description);

    auto *backButton = new QPushButton("Back");
    backButton->setObjectName("secondaryButton");
    backButton->setCursor(Qt::PointingHandCursor);

    headerLayout->addLayout(titleLayout);
    headerLayout->addStretch();
    headerLayout->addWidget(backButton);

    mainLayout->addLayout(headerLayout);

    // Main content
    auto *contentLayout = new QHBoxLayout();
    contentLayout->setSpacing(18);

    // Presets panel
    auto *presetsPanel = new QFrame();
    presetsPanel->setObjectName("rulesPresetsPanel");
    presetsPanel->setFixedWidth(270);

    auto *presetsLayout = new QVBoxLayout(presetsPanel);
    presetsLayout->setContentsMargins(18, 18, 18, 18);
    presetsLayout->setSpacing(12);

    auto *presetsTitle = new QLabel("Presets");
    presetsTitle->setObjectName("rulesSectionTitle");

    auto *builtInLabel = new QLabel("BUILT-IN PRESETS");
    builtInLabel->setObjectName("rulesCategoryLabel");

    auto *builtInList = new QListWidget();
    builtInList->setObjectName("builtInPresetList");

    auto *customHeader = new QHBoxLayout();

    auto *customLabel = new QLabel("MY PRESETS");
    customLabel->setObjectName("rulesCategoryLabel");

    auto *newPresetButton = new QPushButton("+ New");
    newPresetButton->setObjectName("iconButton");
    newPresetButton->setCursor(Qt::PointingHandCursor);

    customHeader->addWidget(customLabel);
    customHeader->addStretch();
    customHeader->addWidget(newPresetButton);

    auto *customList = new QListWidget();
    customList->setObjectName("builtInPresetList");

    presetsLayout->addWidget(presetsTitle);
    presetsLayout->addWidget(builtInLabel);
    presetsLayout->addWidget(builtInList, 1);
    presetsLayout->addLayout(customHeader);
    presetsLayout->addWidget(customList, 1);

    // Preset editor panel
    auto *editorPanel = new QFrame();
    editorPanel->setObjectName("rulesEditorPanel");

    auto *editorLayout = new QVBoxLayout(editorPanel);
    editorLayout->setContentsMargins(22, 22, 22, 22);
    editorLayout->setSpacing(12);

    auto *editorTitle = new QLabel("Preset Configuration");
    editorTitle->setObjectName("rulesSectionTitle");

    auto *presetNameLabel = new QLabel();
    presetNameLabel->setObjectName("rulesPresetName");

    auto *presetDescriptionLabel = new QLabel();
    presetDescriptionLabel->setObjectName("rulesPresetDescription");
    presetDescriptionLabel->setWordWrap(true);

    auto *rulesHeaderLayout = new QHBoxLayout();

    auto *rulesHeading = new QLabel("ORGANIZATION RULES");
    rulesHeading->setObjectName("rulesCategoryLabel");

    auto *addRuleButton = new QPushButton("+ Add Rule");
    addRuleButton->setObjectName("iconButton");
    addRuleButton->setCursor(Qt::PointingHandCursor);

    auto *editPresetButton = new QPushButton("Edit Preset");
    editPresetButton->setObjectName("iconButton");
    editPresetButton->setCursor(Qt::PointingHandCursor);

    rulesHeaderLayout->addWidget(rulesHeading);
    rulesHeaderLayout->addStretch();
    rulesHeaderLayout->addWidget(editPresetButton);
    rulesHeaderLayout->addWidget(addRuleButton);


    auto *rulesList = new QVBoxLayout();
    rulesList->setSpacing(8);

    editorLayout->addWidget(editorTitle);
    editorLayout->addWidget(presetNameLabel);
    editorLayout->addWidget(presetDescriptionLabel);
    editorLayout->addSpacing(12);
    editorLayout->addLayout(rulesHeaderLayout);
    editorLayout->addLayout(rulesList);
    editorLayout->addStretch();

    contentLayout->addWidget(presetsPanel);
    contentLayout->addWidget(editorPanel, 1);

    mainLayout->addLayout(contentLayout, 1);

    // Load built-in presets
    profiles = BuiltInProfiles::getAll();

    const int builtInCount = profiles.size();

    for (const OrganizationProfile& profile : profiles)
    {
        builtInList->addItem(profile.name);
    }

    // Display the selected preset
    auto updatePresetDetails = [=, this](int index)
    {
        while (QLayoutItem *item = rulesList->takeAt(0))
        {
            if (QWidget *widget = item->widget())
            {
                widget->deleteLater();
            }

            delete item;
        }

        if (index < 0 || index >= profiles.size())
        {
            presetNameLabel->clear();
            presetDescriptionLabel->clear();

            addRuleButton->setVisible(false);
            editPresetButton->setVisible(false);

            return;
        }

        const OrganizationProfile& profile = profiles[index];

        addRuleButton->setVisible(!profile.isBuiltIn);
        editPresetButton->setVisible(!profile.isBuiltIn);

        presetNameLabel->setText(profile.name);
        presetDescriptionLabel->setText(profile.description);

        if (profile.rules.isEmpty())
        {
            auto *emptyLabel = new QLabel(
                "This preset doesn't have any rules yet."
            );

            emptyLabel->setObjectName("rulesEmptyLabel");
            rulesList->addWidget(emptyLabel);
        }

        for (const OrganizationRule& rule : profile.rules)
        {
            QStringList criteria;

            if (!rule.extensions.isEmpty())
            {
                criteria.append(
                    "Extensions: " + rule.extensions.join(", ")
                );
            }

            if (!rule.nameKeywords.isEmpty())
            {
                criteria.append(
                    "Filename keywords: " +
                    rule.nameKeywords.join(", ")
                );
            }

            auto *ruleCard = new QFrame();
            ruleCard->setObjectName("presetRuleCard");

            auto *ruleLayout = new QVBoxLayout(ruleCard);
            ruleLayout->setContentsMargins(12, 10, 12, 10);
            ruleLayout->setSpacing(5);

            auto *ruleName = new QLabel(rule.name);
            ruleName->setObjectName("presetRuleName");

            auto *ruleCriteria = new QLabel(
                criteria.join("\n")
            );

            ruleCriteria->setObjectName("presetRuleCriteria");
            ruleCriteria->setWordWrap(true);

            ruleLayout->addWidget(ruleName);
            ruleLayout->addWidget(ruleCriteria);

            rulesList->addWidget(ruleCard);
        }
    };

    // Built-in preset selection
    connect(
        builtInList,
        &QListWidget::currentRowChanged,
        this,
        [=](int row)
        {
            if (row < 0)
                return;

            customList->blockSignals(true);
            customList->setCurrentRow(-1);
            customList->blockSignals(false);

            updatePresetDetails(row);
        }
    );

    // Custom preset selection
    connect(
        customList,
        &QListWidget::currentRowChanged,
        this,
        [=](int row)
        {
            if (row < 0)
                return;

            builtInList->blockSignals(true);
            builtInList->setCurrentRow(-1);
            builtInList->blockSignals(false);

            updatePresetDetails(builtInCount + row);
        }
    );

    // Add a rule to the selected custom preset
    connect(addRuleButton, &QPushButton::clicked,
            this, [this, builtInList, customList, builtInCount,
                updatePresetDetails]()
    {
        const int customRow = customList->currentRow();

        if (customRow < 0)
        {
            return;
        }

        const int profileIndex = builtInCount + customRow;

        if (profileIndex >= profiles.size() ||
            profiles[profileIndex].isBuiltIn)
        {
            return;
        }

        RuleDialog dialog(this);

        if (dialog.exec() != QDialog::Accepted)
        {
            return;
        }

        OrganizationRule newRule = dialog.rule();

        profiles[profileIndex].rules.append(newRule);

        updatePresetDetails(profileIndex);
    });

    // Create a custom preset
    connect(newPresetButton, &QPushButton::clicked,
            this, [this, customList]()
    {
        PresetDialog dialog(this);

        if (dialog.exec() != QDialog::Accepted)
        {
            return;
        }

        OrganizationProfile profile;

        profile.id = QUuid::createUuid().toString(
            QUuid::WithoutBraces
        );

        profile.name = dialog.presetName();
        profile.description = dialog.presetDescription();
        profile.isBuiltIn = false;

        profiles.append(profile);

        customList->addItem(profile.name);
        customList->setCurrentRow(customList->count() - 1);
    });

    // Select the first built-in preset
    if (!profiles.isEmpty())
    {
        builtInList->setCurrentRow(0);
    }

    // Back navigation
    connect(
        backButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            if (backCallback)
            {
                backCallback();
            }
        }
    );
}

void RulesPage::setBackCallback(std::function<void()> callback)
{
    backCallback = std::move(callback);
}
