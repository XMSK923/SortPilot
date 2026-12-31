
#include "rules_page.h"

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QListWidgetItem>
#include <QStringList>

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

    auto *presetList = new QListWidget();
    presetList->setObjectName("builtInPresetList");

    presetsLayout->addWidget(presetsTitle);
    presetsLayout->addWidget(builtInLabel);
    presetsLayout->addWidget(presetList, 1);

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

    auto *rulesHeading = new QLabel("ORGANIZATION RULES");
    rulesHeading->setObjectName("rulesCategoryLabel");

    auto *rulesList = new QVBoxLayout();
    rulesList->setSpacing(8);

    editorLayout->addWidget(editorTitle);
    editorLayout->addWidget(presetNameLabel);
    editorLayout->addWidget(presetDescriptionLabel);
    editorLayout->addSpacing(12);
    editorLayout->addWidget(rulesHeading);
    editorLayout->addLayout(rulesList);
    editorLayout->addStretch();

    contentLayout->addWidget(presetsPanel);
    contentLayout->addWidget(editorPanel, 1);

    mainLayout->addLayout(contentLayout, 1);

    // Load built-in presets
    const QVector<OrganizationProfile> profiles =
        BuiltInProfiles::getAll();

    for (const OrganizationProfile& profile : profiles)
    {
        auto *item = new QListWidgetItem(profile.name);
        item->setData(Qt::UserRole, profile.id);

        presetList->addItem(item);
    }

    // Update the editor when a preset is selected
    auto updatePresetDetails = [=](int row)
    {
        // Clear previous rule widgets
        while (QLayoutItem *item = rulesList->takeAt(0))
        {
            if (QWidget *widget = item->widget())
            {
                widget->deleteLater();
            }

            delete item;
        }

        if (row < 0 || row >= profiles.size())
        {
            presetNameLabel->clear();
            presetDescriptionLabel->clear();
            return;
        }

        const OrganizationProfile& profile = profiles[row];

        presetNameLabel->setText(profile.name);
        presetDescriptionLabel->setText(profile.description);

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
                    "Filename keywords: " + rule.nameKeywords.join(", ")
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

    connect(
        presetList,
        &QListWidget::currentRowChanged,
        this,
        updatePresetDetails
    );

    // Select the first preset by default
    if (!profiles.isEmpty())
    {
        presetList->setCurrentRow(0);
    }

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
