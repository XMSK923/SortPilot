#include "main_window.h"
#include "pages/organization_page.h"
#include "pages/rules_page.h"
#include "pages/main_menu_page.h"

#include <QScreen>
#include <QGuiApplication>
#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QDebug>
#include <QMessageBox>
#include <QTimer>
#include <QCoreApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      pageStack(nullptr),
      profileRepository(databaseManager),
      profileService(profileRepository)
{
    // Initialize the application database.
    QString errorMessage;

    if (!databaseManager.initialize(errorMessage))
    {
        QMessageBox::critical(
            nullptr,
            "Database Initialization Error",
            errorMessage
        );

        // Exit safely after the application event loop starts.
        QTimer::singleShot(
            0,
            QCoreApplication::instance(),
            []()
            {
                QCoreApplication::exit(1);
            }
        );

        return;
    }

    setWindowTitle("SortPilot");
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);

    // Fill the available screen area and prevent resizing.
    if (QScreen *screen = QGuiApplication::primaryScreen())
    {
        const QRect screenArea = screen->availableGeometry();
        setGeometry(screenArea);
        setFixedSize(screenArea.size());
    }

    // Central window container
    auto *centralWidget = new QWidget(this);
    centralWidget->setObjectName("centralWidget");
    setCentralWidget(centralWidget);

    auto *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Shared custom title bar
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
    minimizeButton->setFixedSize(40, 30);

    auto *closeButton = new QToolButton();
    closeButton->setObjectName("closeButton");
    closeButton->setText("×");
    closeButton->setToolTip("Close");
    closeButton->setFixedSize(40, 30);

    titleBarLayout->addWidget(minimizeButton);
    titleBarLayout->addWidget(closeButton);

    connect(minimizeButton, &QToolButton::clicked,
            this, &QWidget::showMinimized);

    connect(closeButton, &QToolButton::clicked,
            this, &QWidget::close);

    mainLayout->addWidget(titleBar);

    // Page container
    pageStack = new QStackedWidget();

    mainLayout->addWidget(pageStack, 1);

    // Add pages
    auto *mainMenuPage = new MainMenuPage();
    auto *organizationPage = new OrganizationPage();
    auto *rulesPage = new RulesPage(profileService);


    pageStack->addWidget(mainMenuPage);
    pageStack->addWidget(organizationPage);
    pageStack->addWidget(rulesPage);


    // Show Organization page after a successful scan.
    mainMenuPage->setScanCompletedCallback(
        [this, organizationPage](
            const QString& folderPath,
            const QVector<FileInfo>& scannedFiles)
        {
            organizationPage->setFolderPath(folderPath);
            organizationPage->setScannedFiles(scannedFiles);

            pageStack->setCurrentWidget(organizationPage);
        }
    );

    // Open Rules & Grouping page.
    mainMenuPage->setRulesPageCallback(
        [this, rulesPage]()
        {
            pageStack->setCurrentWidget(rulesPage);
        }
    );

    // Return to Main Menu.
    rulesPage->setBackCallback(
        [this, mainMenuPage]()
        {
            pageStack->setCurrentWidget(mainMenuPage);
        }
    );
}