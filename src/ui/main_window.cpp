
#include "main_window.h"

#include <QLabel>
#include <QPushButton>
#include <QPixmap>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QFont>
#include <QFileDialog>
#include <QDir>
#include <QToolButton>
#include <QScreen>
#include <QGuiApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("SortPilot");
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);

    // Fill the available screen area and prevent resizing.
    if (QScreen *screen = QGuiApplication::primaryScreen())
    {
        const QRect screenArea = screen->availableGeometry();
        setGeometry(screenArea);
        setFixedSize(screenArea.size());
    }

    // Main window
    auto *centralWidget = new QWidget(this);
    centralWidget->setObjectName("centralWidget");
    setCentralWidget(centralWidget);

    auto *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(16);

    // Custom title bar
    auto *titleBar = new QFrame();
    titleBar->setObjectName("titleBar");
    titleBar->setFixedHeight(42);

    auto *titleBarLayout = new QHBoxLayout(titleBar);
    titleBarLayout->setContentsMargins(20, 0, 12, 0);
    titleBarLayout->setSpacing(8);

    auto *appTitle = new QLabel("SortPilot");
    appTitle->setObjectName("appTitle");

    titleBarLayout->addWidget(appTitle);
    titleBarLayout->addStretch();

    auto *minimizeButton = new QToolButton();
    minimizeButton->setObjectName("titleBarButton");
    minimizeButton->setText("—");
    minimizeButton->setToolTip("Minimize");

    auto *closeButton = new QToolButton();
    closeButton->setObjectName("closeButton");
    closeButton->setText("×");
    closeButton->setToolTip("Close");

    minimizeButton->setFixedSize(40, 30);
    closeButton->setFixedSize(40, 30);

    titleBarLayout->addWidget(minimizeButton);
    titleBarLayout->addWidget(closeButton);

    connect(minimizeButton, &QToolButton::clicked,
            this, &QWidget::showMinimized);

    connect(closeButton, &QToolButton::clicked,
            this, &QWidget::close);

    mainLayout->addWidget(titleBar);

    // Top-right Settings button
    auto *topLayout = new QHBoxLayout();
    topLayout->setContentsMargins(20, 0, 20, 0);
    topLayout->addStretch();

    auto *settingsButton = new QPushButton("⚙  Settings");
    settingsButton->setCursor(Qt::PointingHandCursor);
    settingsButton->setFixedHeight(36);
    settingsButton->setEnabled(false);
    settingsButton->setToolTip("Settings will be available in a later stage.");

    topLayout->addWidget(settingsButton);
    mainLayout->addLayout(topLayout);

    // Brand header
    auto *headerLayout = new QVBoxLayout();
    headerLayout->setAlignment(Qt::AlignCenter);
    headerLayout->setSpacing(8);

    auto *logoLabel = new QLabel();
    logoLabel->setAlignment(Qt::AlignCenter);

    QPixmap logo(":/images/logo.png");

    if (!logo.isNull())
    {
        logoLabel->setPixmap(
            logo.scaled(
                240,
                160,
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
            )
        );
    }

    headerLayout->addWidget(logoLabel);

    mainLayout->addLayout(headerLayout);

    // Main content area
    auto *contentLayout = new QHBoxLayout();
    contentLayout->setContentsMargins(20, 0, 20, 0);
    contentLayout->setSpacing(24);

    // Left column
    auto *leftColumn = new QVBoxLayout();
    leftColumn->setSpacing(24);

    // Folder selection panel
    auto *folderPanel = new QFrame();
    folderPanel->setObjectName("folderPanel");

    auto *folderPanelLayout = new QVBoxLayout(folderPanel);
    folderPanelLayout->setContentsMargins(24, 24, 24, 24);
    folderPanelLayout->setSpacing(16);

    // Panel heading
    auto *folderTitle = new QLabel("Choose a folder to organize");
    folderTitle->setObjectName("folderTitle");

    auto *folderDescription = new QLabel(
        "SortPilot scans your folder locally and builds a preview "
        "plan first. No files are moved until you review and approve."
    );

    folderDescription->setObjectName("folderDescription");
    folderDescription->setWordWrap(true);

    folderPanelLayout->addWidget(folderTitle);
    folderPanelLayout->addWidget(folderDescription);

    // Main action buttons
    auto *actionLayout = new QHBoxLayout();
    actionLayout->setSpacing(12);

    auto *selectFolderButton = new QPushButton("Select folder");
    selectFolderButton->setObjectName("primaryButton");
    selectFolderButton->setCursor(Qt::PointingHandCursor);
    selectFolderButton->setFixedHeight(42);

    auto *scanTestButton = new QPushButton("Scan SortPilot_Test");
    scanTestButton->setObjectName("secondaryButton");
    scanTestButton->setFixedHeight(42);
    scanTestButton->setEnabled(false);
    scanTestButton->setToolTip(
        "File scanning will be connected in a later development stage."
    );

    actionLayout->addWidget(selectFolderButton);
    actionLayout->addWidget(scanTestButton);
    actionLayout->addStretch();

    folderPanelLayout->addLayout(actionLayout);

    // Selected folder information
    auto *selectedFolderLabel = new QLabel("No folder selected");
    selectedFolderLabel->setObjectName("selectedFolderLabel");
    selectedFolderLabel->setWordWrap(true);

    folderPanelLayout->addWidget(selectedFolderLabel);

    // Select folder functionality
    connect(
        selectFolderButton,
        &QPushButton::clicked,
        this,
        [this, selectedFolderLabel]()
        {
            const QString folderPath = QFileDialog::getExistingDirectory(
                this,
                "Select a folder to organize",
                QDir::homePath()
            );

            if (!folderPath.isEmpty())
            {
                selectedFolderLabel->setText(
                    "Selected folder: " + QDir::toNativeSeparators(folderPath)
                );
            }
        }
    );

    // Separator
    auto *separator = new QFrame();
    separator->setFrameShape(QFrame::HLine);
    separator->setObjectName("panelSeparator");

    folderPanelLayout->addWidget(separator);

    // Quick scan section
    auto *quickScanTitle = new QLabel("QUICK SCAN");
    quickScanTitle->setObjectName("sectionLabel");

    folderPanelLayout->addWidget(quickScanTitle);

    auto *quickScanLayout = new QHBoxLayout();
    quickScanLayout->setSpacing(8);

    const QStringList quickScanFolders = {
        "↓  Downloads",
        "▣  Desktop",
        "▤  Documents",
        "▧  Pictures"
    };

    for (const QString &folderName : quickScanFolders)
    {
        auto *button = new QPushButton(folderName);
        button->setObjectName("quickScanButton");
        button->setEnabled(false);
        button->setToolTip(
            "Quick scanning will be available after the scanner is implemented."
        );

        quickScanLayout->addWidget(button);
    }

    folderPanelLayout->addLayout(quickScanLayout);

    leftColumn->addWidget(folderPanel);

    // Recent folders section
    auto *recentSection = new QVBoxLayout();
    recentSection->setSpacing(12);

    auto *recentHeaderLayout = new QHBoxLayout();

    auto *recentTitle = new QLabel("RECENT FOLDERS");
    recentTitle->setObjectName("sectionLabel");

    recentHeaderLayout->addWidget(recentTitle);
    recentHeaderLayout->addStretch();

    recentSection->addLayout(recentHeaderLayout);

    // Empty state until recent-folder history is implemented
    auto *recentEmptyLabel = new QLabel(
        "Your recently selected folders will appear here."
    );

    recentEmptyLabel->setObjectName("recentEmptyLabel");
    recentEmptyLabel->setAlignment(Qt::AlignCenter);
    recentEmptyLabel->setMinimumHeight(64);

    recentSection->addWidget(recentEmptyLabel);

    leftColumn->addLayout(recentSection);


// Right column
    auto *rightColumn = new QVBoxLayout();
    rightColumn->setSpacing(16);

    // ==============================
    // Rules & Grouping card
    // ==============================

    auto *rulesCard = new QFrame();
    rulesCard->setObjectName("summaryCard");

    auto *rulesLayout = new QVBoxLayout(rulesCard);
    rulesLayout->setContentsMargins(16, 16, 16, 16);
    rulesLayout->setSpacing(12);

    // Card heading
    auto *rulesHeader = new QHBoxLayout();

    auto *rulesTitle = new QLabel("⚙  Rules & Grouping");
    rulesTitle->setObjectName("cardTitle");

    auto *configureLabel = new QLabel("Configure  ›");
    configureLabel->setObjectName("cardLink");

    rulesHeader->addWidget(rulesTitle);
    rulesHeader->addStretch();
    rulesHeader->addWidget(configureLabel);

    rulesLayout->addLayout(rulesHeader);

    // Project-aware grouping
    auto *groupingPanel = new QFrame();
    groupingPanel->setObjectName("innerPanel");

    auto *groupingLayout = new QVBoxLayout(groupingPanel);
    groupingLayout->setContentsMargins(12, 10, 12, 10);
    groupingLayout->setSpacing(6);

    auto *groupingHeader = new QHBoxLayout();

    auto *groupingTitle = new QLabel("Project-aware grouping");
    groupingTitle->setObjectName("innerTitle");

    auto *groupingStatus = new QLabel("Preview");
    groupingStatus->setObjectName("statusBadge");

    groupingHeader->addWidget(groupingTitle);
    groupingHeader->addStretch();
    groupingHeader->addWidget(groupingStatus);

    auto *groupingDescription = new QLabel(
        "Keeps related files (e.g. Report.pdf, Deck.pptx, "
        "Source.zip) together in one project folder."
    );
    groupingDescription->setObjectName("cardDescription");
    groupingDescription->setWordWrap(true);

    groupingLayout->addLayout(groupingHeader);
    groupingLayout->addWidget(groupingDescription);

    rulesLayout->addWidget(groupingPanel);

    // Extension presets
    auto *presetsTitle = new QLabel("DEFAULT EXTENSION PRESETS");
    presetsTitle->setObjectName("sectionLabel");

    rulesLayout->addWidget(presetsTitle);

    auto *presetsGrid = new QGridLayout();
    presetsGrid->setSpacing(6);

    const QStringList presetNames = {
        "Documents", "Presentations",
        "Images", "Videos",
        "Archives"
    };

    const QStringList presetExtensions = {
        ".pdf  .docx", ".pptx  .key",
        ".png  .jpg", ".mp4  .mkv",
        ".zip  .rar  .7z"
    };

    for (int i = 0; i < presetNames.size(); ++i)
    {
        auto *preset = new QFrame();
        preset->setObjectName("presetItem");

        auto *presetLayout = new QHBoxLayout(preset);
        presetLayout->setContentsMargins(8, 4, 8, 4);
        presetLayout->setSpacing(4);

        auto *nameLabel = new QLabel(presetNames[i]);
        nameLabel->setObjectName("presetName");

        auto *extensionLabel = new QLabel(presetExtensions[i]);
        extensionLabel->setObjectName("presetExtension");

        presetLayout->addWidget(nameLabel);
        presetLayout->addStretch();
        presetLayout->addWidget(extensionLabel);

        const int row = i / 2;
        const int column = i % 2;

        if (i == 4)
        {
            presetsGrid->addWidget(preset, row, 0, 1, 2);
        }
        else
        {
            presetsGrid->addWidget(preset, row, column);
        }
    }

    rulesLayout->addLayout(presetsGrid);

    // Exclusions and conflicts
    auto *rulesFooter = new QLabel(
        "Exclusions: *.tmp, ~$*       Conflicts: Rename"
    );
    rulesFooter->setObjectName("rulesFooter");
    rulesLayout->addWidget(rulesFooter);

    rightColumn->addWidget(rulesCard);

    // ==============================
    // History & Rollback card
    // ==============================

    auto *historyCard = new QFrame();
    historyCard->setObjectName("summaryCard");

    auto *historyLayout = new QVBoxLayout(historyCard);
    historyLayout->setContentsMargins(16, 16, 16, 16);
    historyLayout->setSpacing(12);

    // Card heading
    auto *historyHeader = new QHBoxLayout();

    auto *historyTitle = new QLabel("↶  History & Rollback");
    historyTitle->setObjectName("cardTitle");

    auto *viewAllLabel = new QLabel("View all  ›");
    viewAllLabel->setObjectName("cardLink");

    historyHeader->addWidget(historyTitle);
    historyHeader->addStretch();
    historyHeader->addWidget(viewAllLabel);

    historyLayout->addLayout(historyHeader);

    // Empty history state
    auto *historyEmpty = new QLabel(
        "No organization history yet.\n"
        "Completed organization operations will appear here."
    );

    historyEmpty->setObjectName("historyEmpty");
    historyEmpty->setAlignment(Qt::AlignCenter);
    historyEmpty->setWordWrap(true);
    historyEmpty->setMinimumHeight(90);

    historyLayout->addWidget(historyEmpty);

    rightColumn->addWidget(historyCard);

    // Add both columns using the original 7:5 ratio
    contentLayout->addLayout(leftColumn, 7);
    contentLayout->addLayout(rightColumn, 5);


    mainLayout->addLayout(contentLayout, 1);

    // Bottom status bar
    auto *footer = new QFrame();
    footer->setObjectName("footer");
    footer->setFixedHeight(48);

    auto *footerLayout = new QHBoxLayout(footer);
    footerLayout->setContentsMargins(24, 8, 24, 8);

    auto *offlineLabel = new QLabel(
        "If SortPilot helped you, consider supporting its development."
    );

    auto *platformLabel = new QLabel(
        "Free & local · Windows 10/11"
    );

    footerLayout->addWidget(offlineLabel);
    footerLayout->addStretch();
    footerLayout->addWidget(platformLabel);

    mainLayout->addWidget(footer);

    // Main Menu styling
    setStyleSheet(R"(
        QMainWindow,
        QWidget#centralWidget {
            background-color: #0A0E16;
        }

        QLabel {
            color: #A3ABBF;
            font-family: "Commissioner";
        }

        QPushButton {
            background-color: #19202D;
            color: #DDE5FA;
            border: 1px solid #3F4859;
            border-radius: 8px;
            padding: 6px 12px;
            font-family: "Commissioner";
            font-size: 13px;
            font-weight: 600;
        }

        QPushButton:hover:!disabled {
            background-color: #242C3C;
        }

        QPushButton:disabled {
            color: #70798B;
            background-color: #131A25;
            border-color: #303949;
        }

        QPushButton#primaryButton {
            background-color: #B6C6EE;
            color: #304060;
            border: none;
            padding: 8px 16px;
        }

        QPushButton#primaryButton:hover {
            background-color: #D9E3FF;
        }

        QPushButton#secondaryButton {
            background-color: #1D2635;
            color: #DDE5FA;
            border: 1px solid #3F4859;
        }

        QFrame#folderPanel {
            background-color: #0E131D;
            border: 1px solid #3F4859;
            border-radius: 12px;
        }

        QLabel#folderTitle {
            color: #DDE5FA;
            font-family: "Mona Sans";
            font-size: 24px;
            font-weight: 600;
        }

        QLabel#folderDescription {
            color: #A3ABBF;
            font-size: 14px;
        }

        QLabel#selectedFolderLabel {
            color: #A3ABBF;
            font-family: "Source Code Pro";
            font-size: 12px;
        }

        QLabel#sectionLabel {
            color: #A3ABBF;
            font-size: 12px;
            font-weight: 600;
        }

        QPushButton#quickScanButton {
            background-color: #131A25;
            border: none;
            border-radius: 8px;
            padding: 8px 10px;
            font-size: 12px;
        }

        QFrame#panelSeparator {
            color: #3F4859;
            background-color: #3F4859;
            max-height: 1px;
        }

        QLabel#recentEmptyLabel {
            background-color: #0E131D;
            border: 1px solid #19202D;
            border-radius: 8px;
            color: #70798B;
            font-size: 12px;
        }

        QFrame#footer {
            background-color: #19202D;
            border-top: 1px solid #3F4859;
        }
        
        QFrame#summaryCard {
            background-color: #0E131D;
            border: 1px solid #3F4859;
            border-radius: 8px;
        }

        QLabel#cardTitle {
            color: #DDE5FA;
            font-size: 15px;
            font-weight: 600;
        }

        QLabel#cardLink {
            color: #B6C6EE;
            font-size: 12px;
        }

        QFrame#innerPanel {
            background-color: #131A25;
            border: none;
            border-radius: 8px;
        }

        QLabel#innerTitle {
            color: #DDE5FA;
            font-size: 12px;
            font-weight: 600;
        }

        QLabel#statusBadge {
            color: #A1FFEF;
            background-color: #005B51;
            border-radius: 4px;
            padding: 3px 7px;
            font-size: 11px;
        }

        QLabel#cardDescription {
            color: #A3ABBF;
            font-size: 12px;
        }

        QFrame#presetItem {
            background-color: #131A25;
            border: none;
            border-radius: 6px;
        }

        QLabel#presetName {
            color: #DDE5FA;
            font-size: 11px;
        }

        QLabel#presetExtension {
            color: #A3ABBF;
            font-family: "Source Code Pro";
            font-size: 10px;
        }

        QLabel#rulesFooter {
            color: #A3ABBF;
            font-size: 10px;
            border-top: 1px solid #3F4859;
            padding-top: 10px;
        }

        QLabel#historyEmpty {
            background-color: #131A25;
            border: none;
            border-radius: 8px;
            color: #70798B;
            font-size: 12px;
        }
            
        QFrame#titleBar {
            background-color: #0A0E16;
            border-bottom: 1px solid #19202D;
        }

        QLabel#appTitle {
            color: #DDE5FA;
            font-family: "Mona Sans";
            font-size: 15px;
            font-weight: 600;
        }

        QToolButton#titleBarButton,
        QToolButton#closeButton {
            background-color: transparent;
            color: #A3ABBF;
            border: none;
            border-radius: 5px;
            font-size: 17px;
        }

        QToolButton#titleBarButton:hover {
            background-color: #242C3C;
            color: #DDE5FA;
        }

        QToolButton#closeButton:hover {
            background-color: #C42B3A;
            color: white;
        }

    )");
}
