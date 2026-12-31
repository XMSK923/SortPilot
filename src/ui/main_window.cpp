#include "main_window.h"
#include "pages/organization_page.h"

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

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      pageStack(nullptr)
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
    qDebug() << "CHECK 5: Before MainMenuPage";
    auto *mainMenuPage = new MainMenuPage();
    qDebug() << "CHECK 6: MainMenuPage created";

    qDebug() << "CHECK 7: Before OrganizationPage";
    auto *organizationPage = new OrganizationPage();
    qDebug() << "CHECK 8: OrganizationPage created";

    pageStack->addWidget(mainMenuPage);
    pageStack->addWidget(organizationPage);

    qDebug() << "CHECK 9: Pages added";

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
    // Shared window styling
    setStyleSheet(R"(
        QMainWindow,
        QWidget#centralWidget {
            background-color: #0A0E16;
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
            padding: 0px;
            margin: 0px;
            font-family: "Commissioner";
            font-size: 17px;
            font-weight: 400;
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