
#include "rules_page.h"

#include "ui/widgets/preset_dialog.h"
#include "ui/widgets/rule_dialog.h"
#include "ui/widgets/delete_confirmation_dialog.h"
#include "profiles/profile_service.h"

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QListWidgetItem>
#include <QStringList>
#include <QUuid>
#include <QEnterEvent>
#include <QMouseEvent>
#include <QEvent>
#include <QMessageBox>
#include <functional>

// Hover action row
class RulesPage::HoverActionRow : public QFrame
{
public:
    explicit HoverActionRow(
        const QString& title,
        const QString& details = QString(),
        QWidget *parent = nullptr
    )
        : QFrame(parent)
    {
        setObjectName("presetRuleCard");
        setMouseTracking(true);

        auto *mainLayout = new QHBoxLayout(this);
        mainLayout->setContentsMargins(12, 10, 12, 10);
        mainLayout->setSpacing(12);

        // Row information
        auto *textLayout = new QVBoxLayout();
        textLayout->setSpacing(5);

        auto *titleLabel = new QLabel(title);
        titleLabel->setObjectName("presetRuleName");

        textLayout->addWidget(titleLabel);

        if (!details.isEmpty())
        {
            auto *detailsLabel = new QLabel(details);
            detailsLabel->setObjectName("presetRuleCriteria");
            detailsLabel->setWordWrap(true);

            textLayout->addWidget(detailsLabel);
        }

        mainLayout->addLayout(textLayout, 1);

        // Hover actions
        actionContainer = new QWidget();

        auto *actionLayout = new QHBoxLayout(actionContainer);
        actionLayout->setContentsMargins(0, 0, 0, 0);
        actionLayout->setSpacing(5);

        editButton = new QPushButton("Edit");
        editButton->setObjectName("hoverActionButton");
        editButton->setCursor(Qt::PointingHandCursor);

        deleteButton = new QPushButton("Delete");
        deleteButton->setObjectName("hoverDeleteButton");
        deleteButton->setCursor(Qt::PointingHandCursor);

        actionLayout->addWidget(editButton);
        actionLayout->addWidget(deleteButton);

        mainLayout->addWidget(actionContainer);

        actionContainer->hide();

        // Action callbacks
        connect(editButton, &QPushButton::clicked,
                this, [this]()
        {
            if (editCallback)
            {
                editCallback();
            }
        });

        connect(deleteButton, &QPushButton::clicked,
                this, [this]()
        {
            if (deleteCallback)
            {
                deleteCallback();
            }
        });
    }

    void setEditCallback(std::function<void()> callback)
    {
        editCallback = std::move(callback);
    }

    void setDeleteCallback(std::function<void()> callback)
    {
        deleteCallback = std::move(callback);
    }

    void setRowClickedCallback(std::function<void()> callback)
    {
        rowClickedCallback = std::move(callback);
    }

protected:
    void enterEvent(QEnterEvent *event) override
    {
        actionContainer->show();
        QFrame::enterEvent(event);
    }

    void leaveEvent(QEvent *event) override
    {
        actionContainer->hide();
        QFrame::leaveEvent(event);
    }

    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton && rowClickedCallback)
        {
            rowClickedCallback();
        }

        QFrame::mousePressEvent(event);
    }

private:
    QWidget *actionContainer;

    QPushButton *editButton;
    QPushButton *deleteButton;

    std::function<void()> editCallback;
    std::function<void()> deleteCallback;
    std::function<void()> rowClickedCallback;
};

RulesPage::RulesPage(
    ProfileService& service,
    QWidget *parent
)
    : QWidget(parent),
      profileService(service)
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

    auto *deletePresetButton = new QPushButton("Delete");
    deletePresetButton->setObjectName("hoverDeleteButton");
    deletePresetButton->setCursor(Qt::PointingHandCursor);
    deletePresetButton->setEnabled(false);

    customHeader->addWidget(customLabel);
    customHeader->addStretch();
    customHeader->addWidget(deletePresetButton);
    customHeader->addWidget(newPresetButton);

    auto *customList = new QListWidget();
    customList->setObjectName("builtInPresetList");

    presetsLayout->addWidget(presetsTitle);
    presetsLayout->addWidget(builtInLabel);
    presetsLayout->addWidget(builtInList, 1);
    presetsLayout->addLayout(customHeader);
    presetsLayout->addWidget(customList, 1);

    // Load built-in and custom presets through the service.
    profiles = profileService.getAllProfiles();

    int builtInCount = 0;

    for (const OrganizationProfile& profile : profiles)
    {
        if (profile.isBuiltIn)
        {
            builtInList->addItem(profile.name);
            ++builtInCount;
        }
        else
        {
            customList->addItem(profile.name);
        }
    }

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

    rulesHeaderLayout->addWidget(rulesHeading);
    rulesHeaderLayout->addStretch();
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

    // Display the selected preset.
    updatePresetDetails =
        std::make_shared<std::function<void(int)>>();

    *updatePresetDetails = [
        this,
        rulesList,
        presetNameLabel,
        presetDescriptionLabel,
        addRuleButton
    ](int index)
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

            return;
        }

        const OrganizationProfile& profile = profiles[index];

        addRuleButton->setVisible(!profile.isBuiltIn);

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

        for (int ruleIndex = 0;
             ruleIndex < profile.rules.size();
             ++ruleIndex)
        {
            const OrganizationRule& rule = profile.rules[ruleIndex];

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

            const QString ruleDetails = criteria.join("\n");

            // Built-in rules remain non-editable.
            if (profile.isBuiltIn)
            {
                auto *ruleCard = new QFrame();
                ruleCard->setObjectName("presetRuleCard");

                auto *ruleLayout = new QVBoxLayout(ruleCard);
                ruleLayout->setContentsMargins(12, 10, 12, 10);
                ruleLayout->setSpacing(5);

                auto *ruleName = new QLabel(rule.name);
                ruleName->setObjectName("presetRuleName");

                auto *ruleCriteria = new QLabel(ruleDetails);
                ruleCriteria->setObjectName("presetRuleCriteria");
                ruleCriteria->setWordWrap(true);

                ruleLayout->addWidget(ruleName);
                ruleLayout->addWidget(ruleCriteria);

                rulesList->addWidget(ruleCard);

                continue;
            }

            // Custom rules use hover action rows.
            auto *ruleRow = new HoverActionRow(
                rule.name,
                ruleDetails
            );

            // Edit rule.
            ruleRow->setEditCallback(
                [this, index, ruleIndex]()
                {
                    if (index >= profiles.size() ||
                        ruleIndex >= profiles[index].rules.size())
                    {
                        return;
                    }

                    const OrganizationRule existingRule =
                        profiles[index].rules[ruleIndex];

                    RuleDialog dialog(existingRule, this);

                    if (dialog.exec() != QDialog::Accepted)
                    {
                        return;
                    }

                    OrganizationProfile updatedProfile =
                        profiles[index];

                    OrganizationRule updatedRule = dialog.rule();

                    // Preserve the existing enabled state.
                    updatedRule.enabled = existingRule.enabled;

                    updatedProfile.rules[ruleIndex] = updatedRule;

                    QString errorMessage;

                    if (!profileService.updateProfile(
                            updatedProfile,
                            errorMessage))
                    {
                        QMessageBox::critical(
                            this,
                            "Update Rule Failed",
                            errorMessage
                        );

                        return;
                    }

                    profiles[index] = updatedProfile;

                    if (updatePresetDetails)
                    {
                        (*updatePresetDetails)(index);
                    }
                }
            );

            // Delete rule.
            ruleRow->setDeleteCallback(
                [this, index, ruleIndex]()
                {
                    if (index >= profiles.size() ||
                        ruleIndex >= profiles[index].rules.size())
                    {
                        return;
                    }

                    const QString ruleName =
                        profiles[index].rules[ruleIndex].name;

                    const bool confirmed = ConfirmationDialog::confirm(
                        this,
                        "Delete Rule",
                        "Are you sure you want to delete the rule \"" +
                            ruleName + "\"?"
                    );

                    if (!confirmed)
                    {
                        return;
                    }

                    OrganizationProfile updatedProfile =
                        profiles[index];

                    updatedProfile.rules.removeAt(ruleIndex);

                    QString errorMessage;

                    if (!profileService.updateProfile(
                            updatedProfile,
                            errorMessage))
                    {
                        QMessageBox::critical(
                            this,
                            "Delete Rule Failed",
                            errorMessage
                        );

                        return;
                    }

                    profiles[index] = updatedProfile;

                    if (updatePresetDetails)
                    {
                        (*updatePresetDetails)(index);
                    }
                }
            );

            rulesList->addWidget(ruleRow);
        }
    };

    // Delete a custom preset.
    connect(deletePresetButton, &QPushButton::clicked,
            this, [this, customList, builtInCount]()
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

        const QString profileId = profiles[profileIndex].id;
        const QString profileName = profiles[profileIndex].name;

        const bool confirmed = ConfirmationDialog::confirm(
            this,
            "Delete Preset",
            "Are you sure you want to delete the preset \"" +
                profileName + "\" and all its rules?"
        );

        if (!confirmed)
        {
            return;
        }

        QString errorMessage;

        if (!profileService.deleteProfile(profileId, errorMessage))
        {
            QMessageBox::critical(
                this,
                "Delete Preset Failed",
                errorMessage
            );

            return;
        }

        profiles.removeAt(profileIndex);

        // Prevent intermediate selection changes during deletion.
        customList->blockSignals(true);

        delete customList->takeItem(customRow);

        customList->setCurrentRow(-1);

        customList->blockSignals(false);

        if (customList->count() > 0)
        {
            const int nextRow = qMin(
                customRow,
                customList->count() - 1
            );

            customList->setCurrentRow(nextRow);
        }
        else
        {
            if (updatePresetDetails)
            {
                (*updatePresetDetails)(-1);
            }
        }
    });

    // Built-in preset selection.
    connect(
        builtInList,
        &QListWidget::currentRowChanged,
        this,
        [this, customList](int row)
        {
            if (row < 0)
            {
                return;
            }

            customList->blockSignals(true);
            customList->setCurrentRow(-1);
            customList->blockSignals(false);

            if (this->updatePresetDetails)
            {
                (*this->updatePresetDetails)(row);
            }
        }
    );

    // Custom preset selection.
    connect(
        customList,
        &QListWidget::currentRowChanged,
        this,
        [this, builtInList, builtInCount,
         deletePresetButton](int row)
        {
            deletePresetButton->setEnabled(row >= 0);

            if (row < 0)
            {
                return;
            }

            builtInList->blockSignals(true);
            builtInList->setCurrentRow(-1);
            builtInList->blockSignals(false);

            if (this->updatePresetDetails)
            {
                (*this->updatePresetDetails)(builtInCount + row);
            }
        }
    );

    // Add a rule to the selected custom preset.
    connect(addRuleButton, &QPushButton::clicked,
            this, [this, customList, builtInCount]()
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

        OrganizationProfile updatedProfile =
            profiles[profileIndex];

        updatedProfile.rules.append(dialog.rule());

        QString errorMessage;

        if (!profileService.updateProfile(
                updatedProfile,
                errorMessage))
        {
            QMessageBox::critical(
                this,
                "Add Rule Failed",
                errorMessage
            );

            return;
        }

        profiles[profileIndex] = updatedProfile;

        if (updatePresetDetails)
        {
            (*updatePresetDetails)(profileIndex);
        }
    });

    // Create a custom preset.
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

        QString errorMessage;

        if (!profileService.createProfile(profile, errorMessage))
        {
            QMessageBox::critical(
                this,
                "Create Preset Failed",
                errorMessage
            );

            return;
        }

        profiles.append(profile);

        customList->addItem(profile.name);
        customList->setCurrentRow(customList->count() - 1);
    });

    // Select the first built-in preset.
    if (builtInList->count() > 0)
    {
        builtInList->setCurrentRow(0);
    }

    // Back navigation.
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
