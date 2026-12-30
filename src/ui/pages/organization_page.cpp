
#include "organization_page.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QDir>

namespace
{
    QLabel *makeLabel(
        const QString &text,
        const QString &objectName = QString())
    {
        auto *label = new QLabel(text);

        if (!objectName.isEmpty())
            label->setObjectName(objectName);

        return label;
    }

    QPushButton *makeButton(
        const QString &text,
        const QString &objectName = QString())
    {
        auto *button = new QPushButton(text);

        if (!objectName.isEmpty())
            button->setObjectName(objectName);

        button->setCursor(Qt::PointingHandCursor);

        return button;
    }

    QFrame *makeSeparator()
    {
        auto *separator = new QFrame();
        separator->setObjectName("separator");
        separator->setFrameShape(QFrame::HLine);
        separator->setFixedHeight(1);

        return separator;
    }

    QWidget *makeFileRow(
        const QString &icon,
        const QString &fileName,
        const QString &fileSize,
        bool conflict = false)
    {
        auto *row = new QWidget();
        auto *layout = new QHBoxLayout(row);

        layout->setContentsMargins(36, 0, 12, 0);
        layout->setSpacing(10);
        row->setFixedHeight(42);

        auto *fileIcon = makeLabel(icon, "fileIcon");
        fileIcon->setFixedWidth(16);

        auto *name = makeLabel(fileName, "fileName");

        layout->addWidget(fileIcon);
        layout->addWidget(name);

        if (conflict)
        {
            layout->addWidget(
                makeLabel("→", "conflictArrow"));

            layout->addWidget(
                makeLabel("Invoice_2026_1.pdf", "conflictName"));

            layout->addStretch();

            auto *badge =
                makeLabel("Name conflict", "conflictBadge");

            badge->setFixedHeight(18);
            badge->setAlignment(Qt::AlignCenter);

            layout->addWidget(badge);
        }
        else
        {
            layout->addStretch();

            layout->addWidget(
                makeLabel(fileSize, "fileSize"));

            layout->addWidget(
                makeLabel("⊘", "excludedIcon"));
        }

        return row;
    }

    QWidget *makeFolderRow(
        const QString &folderName,
        const QString &fileCount,
        bool expanded = false,
        bool projectGroup = false)
    {
        auto *row = new QWidget();
        auto *layout = new QHBoxLayout(row);

        layout->setContentsMargins(10, 0, 12, 0);
        layout->setSpacing(10);

        row->setFixedHeight(42);
        row->setObjectName("folderRow");

        auto *arrow = makeLabel(
            expanded ? "⌄" : "›", "treeArrow");

        auto *icon = makeLabel("▱", "folderIcon");

        auto *name = makeLabel(folderName, "folderName");

        layout->addWidget(arrow);
        layout->addWidget(icon);
        layout->addWidget(name);

        if (projectGroup)
        {
            auto *groupBadge =
                makeLabel("♧ Project group", "projectBadge");

            groupBadge->setFixedHeight(18);
            groupBadge->setAlignment(Qt::AlignCenter);

            layout->addWidget(groupBadge);
        }

        layout->addStretch();

        layout->addWidget(
            makeLabel(fileCount, "fileSize"));

        return row;
    }
}

OrganizationPage::OrganizationPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("organizationPage");

    // -------------------------------------------------
    // Main horizontal layout
    // -------------------------------------------------

    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // -------------------------------------------------
    // Left sidebar
    // -------------------------------------------------

    auto *sidebar = new QWidget();
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(220);

    auto *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(14, 24, 14, 20);
    sidebarLayout->setSpacing(8);

    auto *brand = makeLabel(" Sidebar", "sidebarBrand");
    sidebarLayout->addWidget(brand);

    sidebarLayout->addSpacing(18);
    sidebarLayout->addWidget(makeSeparator());
    sidebarLayout->addSpacing(12);

    auto *workspaceLabel =
        makeLabel("WORKSPACE", "sidebarSectionLabel");

    sidebarLayout->addWidget(workspaceLabel);
    sidebarLayout->addSpacing(6);

    auto *organizeButton =
        makeButton("▦   Organize & Preview", "activeNavButton");

    auto *rulesButton =
        makeButton("☷   Rules & Grouping", "navButton");

    auto *historyButton =
        makeButton("◴   History & Rollback", "navButton");

    organizeButton->setMinimumHeight(42);
    rulesButton->setMinimumHeight(42);
    historyButton->setMinimumHeight(42);

    sidebarLayout->addWidget(organizeButton);
    sidebarLayout->addWidget(rulesButton);
    sidebarLayout->addWidget(historyButton);

    sidebarLayout->addStretch();

    sidebarLayout->addWidget(makeSeparator());
    sidebarLayout->addSpacing(12);

    auto *offlineLabel =
        makeLabel("●  LOCAL · OFFLINE", "sidebarStatus");

    sidebarLayout->addWidget(offlineLabel);

    mainLayout->addWidget(sidebar);

    auto *sidebarDivider = new QFrame();
    sidebarDivider->setObjectName("sidebarDivider");
    sidebarDivider->setFrameShape(QFrame::VLine);
    sidebarDivider->setFixedWidth(1);

    mainLayout->addWidget(sidebarDivider);

    // -------------------------------------------------
    // Main content area
    // -------------------------------------------------

    auto *content = new QWidget();
    auto *contentLayout = new QVBoxLayout(content);

    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);

    mainLayout->addWidget(content, 1);

    // -------------------------------------------------
    // Selected folder / scan information bar
    // -------------------------------------------------

    auto *scopeBar = new QWidget();
    scopeBar->setObjectName("scopeBar");
    scopeBar->setFixedHeight(58);

    auto *scopeLayout = new QHBoxLayout(scopeBar);
    scopeLayout->setContentsMargins(24, 0, 24, 0);
    scopeLayout->setSpacing(12);

    folderPathLabel = makeLabel(
        " No folder selected",
        "folderPath");

    auto *scanCount = makeLabel(
        "148 items scanned", "scanCount");

    scopeLayout->addWidget(folderPathLabel);
    scopeLayout->addWidget(scanCount);
    scopeLayout->addStretch();

    auto *changeFolderButton =
        makeButton("▱  Change folder", "secondaryButton");

    auto *settingsButton =
        makeButton("☷  Settings", "secondaryButton");

    auto *rescanButton =
        makeButton("↻", "iconButton");

    scopeLayout->addWidget(changeFolderButton);
    scopeLayout->addWidget(settingsButton);
    scopeLayout->addWidget(rescanButton);

    contentLayout->addWidget(scopeBar);
    contentLayout->addWidget(makeSeparator());

    // -------------------------------------------------
    // Preview workspace
    // -------------------------------------------------

    auto *workspace = new QWidget();
    auto *workspaceLayout = new QHBoxLayout(workspace);

    workspaceLayout->setContentsMargins(20, 28, 20, 20);
    workspaceLayout->setSpacing(0);

    auto *previewPanel = new QWidget();
    previewPanel->setObjectName("previewPanel");
    previewPanel->setMaximumWidth(856);

    auto *previewLayout = new QVBoxLayout(previewPanel);
    previewLayout->setContentsMargins(0, 0, 0, 0);
    previewLayout->setSpacing(12);

    // Preview tabs and summary

    auto *tabsRow = new QHBoxLayout();
    tabsRow->setSpacing(20);

    auto *proposedTab =
        makeButton("Proposed tree", "activeTab");

    auto *destinationTab =
        makeButton("Destination table", "tabButton");

    auto *conflictsTab =
        makeButton("Conflicts   2", "tabButton");

    auto *untouchedTab =
        makeButton("Untouched (7)", "tabButton");

    tabsRow->addWidget(proposedTab);
    tabsRow->addWidget(destinationTab);
    tabsRow->addWidget(conflictsTab);
    tabsRow->addWidget(untouchedTab);

    tabsRow->addStretch();

    auto *summary = makeLabel(
        "7 folders   ·   139 moves   ·   2 conflicts",
        "previewSummary");

    tabsRow->addWidget(summary);

    previewLayout->addLayout(tabsRow);
    previewLayout->addWidget(makeSeparator());

    // Proposed folder tree

    auto *treeLayout = new QVBoxLayout();
    treeLayout->setContentsMargins(0, 0, 0, 0);
    treeLayout->setSpacing(2);

    treeLayout->addWidget(
        makeFolderRow("Q4_Budget/", "3 files  ·  18.4 MB",
                      true, true));

    auto *budgetFiles = new QWidget();
    auto *budgetFilesLayout = new QVBoxLayout(budgetFiles);

    budgetFilesLayout->setContentsMargins(0, 0, 0, 0);
    budgetFilesLayout->setSpacing(0);

    budgetFilesLayout->addWidget(
        makeFileRow("▤", "Q4_Budget_Report.pdf", "4.2 MB"));

    budgetFilesLayout->addWidget(
        makeFileRow("▣", "Q4_Budget_Presentation.pptx", "8.1 MB"));

    budgetFilesLayout->addWidget(
        makeFileRow("▧", "Q4_Budget_Source.zip", "6.1 MB"));

    treeLayout->addWidget(budgetFiles);

    treeLayout->addWidget(
        makeFolderRow("PDF/", "24 files  ·  42.1 MB",
                      true));

    auto *pdfFiles = new QWidget();
    auto *pdfFilesLayout = new QVBoxLayout(pdfFiles);

    pdfFilesLayout->setContentsMargins(0, 0, 0, 0);
    pdfFilesLayout->setSpacing(0);

    pdfFilesLayout->addWidget(
        makeFileRow("⚠", "Invoice_2026.pdf", "", true));

    pdfFilesLayout->addWidget(
        makeFileRow("▤", "Bank_Statement_Nov.pdf", "1.8 MB"));

    treeLayout->addWidget(pdfFiles);

    treeLayout->addWidget(makeSeparator());

    treeLayout->addWidget(
        makeFolderRow("Images/", "58 files"));

    treeLayout->addWidget(
        makeFolderRow("PowerPoint/", "22 files"));

    treeLayout->addWidget(
        makeFolderRow("Archives/", "18 files"));

    treeLayout->addWidget(
        makeFolderRow("Videos/", "14 files"));

    previewLayout->addLayout(treeLayout);

    workspaceLayout->addStretch();
    workspaceLayout->addWidget(previewPanel);
    workspaceLayout->addStretch();

    contentLayout->addWidget(workspace, 1);

    // -------------------------------------------------
    // Bottom execution bar
    // -------------------------------------------------

    auto *bottomBar = new QWidget();
    bottomBar->setObjectName("bottomBar");
    bottomBar->setFixedHeight(60);

    auto *bottomLayout = new QHBoxLayout(bottomBar);
    bottomLayout->setContentsMargins(20, 0, 20, 0);
    bottomLayout->setSpacing(8);

    bottomLayout->addStretch();

    auto *resetButton =
        makeButton("Reset plan edits", "secondaryButton");

    auto *applyButton =
        makeButton("Apply 139 moves", "primaryButton");

    bottomLayout->addWidget(resetButton);
    bottomLayout->addWidget(applyButton);

    contentLayout->addWidget(makeSeparator());
    contentLayout->addWidget(bottomBar);

    // -------------------------------------------------
    // Page styling
    // -------------------------------------------------

    setStyleSheet(R"(
        QWidget#organizationPage {
            background-color: #0A0E16;
            color: #DDE5FA;
        }

        QWidget#sidebar {
            background-color: #0E131E;
        }

        QFrame#sidebarDivider {
            background-color: #293345;
            border: none;
        }

        QWidget#scopeBar {
            background-color: #0E131E;
        }

        QLabel#sidebarBrand {
            color: #DDE5FA;
            font-family: "Mona Sans";
            font-size: 18px;
            font-weight: 700;
        }

        QLabel#sidebarSectionLabel {
            color: #68758C;
            font-family: "Commissioner";
            font-size: 9px;
            font-weight: 700;
            letter-spacing: 1px;
            padding-left: 10px;
        }

        QLabel#sidebarStatus {
            color: #71849A;
            font-family: "Commissioner";
            font-size: 9px;
            font-weight: 600;
            padding-left: 8px;
        }

        QPushButton#activeNavButton,
        QPushButton#navButton {
            text-align: left;
            border: none;
            border-radius: 8px;
            padding: 10px 12px;
            font-family: "Commissioner";
            font-size: 12px;
            font-weight: 600;
        }

        QPushButton#activeNavButton {
            background-color: #1B2434;
            color: #DDE5FA;
        }

        QPushButton#navButton {
            background-color: transparent;
            color: #A3ABBF;
        }

        QPushButton#navButton:hover {
            background-color: #1B2434;
            color: #DDE5FA;
        }

        QLabel#folderPath {
            background-color: transparent;
            color: #DDE5FA;
            border: none;
            padding: 0px;
            font-family: "Source Code Pro";
            font-size: 11px;
        }

        QLabel#scanCount {
            color: #A3ABBF;
            font-size: 11px;
        }

        QPushButton#secondaryButton,
        QPushButton#iconButton {
            background-color: #1B2434;
            color: #DDE5FA;
            border: 1px solid #364155;
            border-radius: 8px;
            padding: 8px 12px;
            font-size: 11px;
            font-weight: 600;
        }

        QPushButton#secondaryButton:hover,
        QPushButton#iconButton:hover {
            background-color: #263248;
        }

        QPushButton#iconButton {
            padding: 7px 10px;
        }

        QLabel#previewSummary {
            color: #A3ABBF;
            font-size: 11px;
        }

        QPushButton#activeTab,
        QPushButton#tabButton {
            background-color: transparent;
            border: none;
            padding: 8px 4px;
            font-size: 12px;
            font-weight: 600;
        }

        QPushButton#activeTab {
            color: #B9C9F2;
            border-bottom: 2px solid #B9C9F2;
        }

        QPushButton#tabButton {
            color: #A3ABBF;
        }

        QPushButton#tabButton:hover {
            color: #DDE5FA;
        }

        QWidget#folderRow {
            background-color: #111722;
            border-radius: 8px;
        }

        QLabel#treeArrow {
            color: #A3ABBF;
            font-size: 17px;
        }

        QLabel#folderIcon {
            color: #B9C9F2;
            font-size: 16px;
        }

        QLabel#folderName,
        QLabel#fileName {
            color: #DDE5FA;
            font-family: "Source Code Pro";
            font-size: 12px;
        }

        QLabel#fileIcon {
            color: #A3ABBF;
            font-size: 14px;
        }

        QLabel#fileSize {
            color: #A3ABBF;
            font-family: "Source Code Pro";
            font-size: 10px;
        }

        QLabel#excludedIcon {
            color: #8793A9;
            font-size: 15px;
            padding-left: 8px;
        }

        QLabel#projectBadge {
            background-color: #50E5D0;
            color: #10232B;
            border-radius: 6px;
            padding: 1px 5px;
            font-size: 9px;
            font-weight: 600;
        }

        QLabel#conflictArrow,
        QLabel#conflictName {
            color: #F1A63B;
            font-family: "Source Code Pro";
            font-size: 11px;
        }

        QLabel#conflictBadge {
            background-color: #704707;
            color: #FFD28A;
            border-radius: 6px;
            padding: 1px 5px;
            font-size: 9px;
        }

        QFrame#separator {
            background-color: #293345;
            border: none;
        }

        QWidget#bottomBar {
            background-color: #1A2231;
        }

        QPushButton#primaryButton {
            background-color: #B9C9F2;
            color: #172033;
            border: none;
            border-radius: 8px;
            padding: 10px 17px;
            font-size: 11px;
            font-weight: 700;
        }

        QPushButton#primaryButton:hover {
            background-color: #D0DAF7;
        }
    )");
}

void OrganizationPage::setFolderPath(const QString& folderPath)
{
    folderPathLabel->setText(
        "▱  " + QDir::toNativeSeparators(folderPath)
    );
}