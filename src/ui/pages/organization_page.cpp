
#include "organization_page.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QDir>
#include <QScrollArea>
#include <QSizePolicy>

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
        name->setMinimumWidth(0);
        name->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Preferred
        );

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

    QString formatFileSize(qint64 bytes)
    {
        if (bytes < 1024)
            return QString("%1 B").arg(bytes);

        double size = bytes / 1024.0;

        if (size < 1024)
            return QString::number(size, 'f', 1) + " KB";

        size /= 1024.0;

        if (size < 1024)
            return QString::number(size, 'f', 1) + " MB";

        size /= 1024.0;

        return QString::number(size, 'f', 1) + " GB";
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

    scanCountLabel = makeLabel(
        "0 items scanned", "scanCount");

    scopeLayout->addWidget(folderPathLabel);
    scopeLayout->addWidget(scanCountLabel);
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
    previewPanel->setMaximumWidth(1050);
    previewPanel->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Preferred
    );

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

    auto *treeContainer = new QWidget();
    treeContainer->setObjectName("treeContainer");

    treeLayout = new QVBoxLayout(treeContainer);
    treeLayout->setContentsMargins(0, 0, 0, 0);
    treeLayout->setSpacing(2);

    auto *treeScrollArea = new QScrollArea();
    treeScrollArea->setWidgetResizable(true);
    treeScrollArea->setWidget(treeContainer);
    treeScrollArea->setFrameShape(QFrame::NoFrame);

    treeScrollArea->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
    );

    treeScrollArea->viewport()->setObjectName("treeViewport");
    
    previewLayout->addWidget(treeScrollArea, 1);


    workspaceLayout->addWidget(previewPanel);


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
}

void OrganizationPage::setFolderPath(const QString& folderPath)
{
    folderPathLabel->setText(
        "▱  " + QDir::toNativeSeparators(folderPath)
    );
}

void OrganizationPage::setScannedFiles(
    const QVector<FileInfo>& files)
{
    // Remove previous preview rows.
    while (QLayoutItem *item = treeLayout->takeAt(0))
    {
        if (QWidget *widget = item->widget())
            delete widget;

        delete item;
    }

    // Update the scan count.
    scanCountLabel->setText(
        QString("%1 items scanned").arg(files.size())
    );

    // Display the scanned files.
    if (files.isEmpty())
    {
        treeLayout->addWidget(
            makeLabel("No files found in this folder.", "fileName")
        );

        return;
    }

    for (const FileInfo& file : files)
    {
        treeLayout->addWidget(
            makeFileRow(
                "▤",
                file.name,
                formatFileSize(file.size)
            )
        );
    }
}