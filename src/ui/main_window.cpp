
#include "main_window.h"

#include <QLabel>
#include <QPushButton>
#include <QPixmap>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QFont>
#include <QGuiApplication>
#include <QScreen>
#include <QStyle>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("SortPilot");
    resize(900, 700);
    setMinimumSize(800, 600);

   

    // Main window
    auto *centralWidget = new QWidget(this);
    centralWidget->setObjectName("centralWidget");
    setCentralWidget(centralWidget);

    auto *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 16, 0, 0);
    mainLayout->setSpacing(20);

    // Top-right Settings button
    auto *topLayout = new QHBoxLayout();
    topLayout->addStretch();

    auto *settingsButton = new QPushButton("⚙  Settings");
    settingsButton->setCursor(Qt::PointingHandCursor);
    settingsButton->setFixedHeight(36);

    topLayout->addWidget(settingsButton);
    mainLayout->addLayout(topLayout);
    topLayout->setContentsMargins(20, 0, 20, 0);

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

    auto *taglineLabel = new QLabel(
        "Smart file organization. Your files, your control."
    );

    taglineLabel->setAlignment(Qt::AlignCenter);
    taglineLabel->setFont(QFont("Commissioner", 13));

    headerLayout->addWidget(taglineLabel);

    mainLayout->addLayout(headerLayout);

    // Space reserved for the main menu content
    mainLayout->addStretch();

    // Bottom status bar
    auto *footer = new QFrame();
    footer->setObjectName("footer");
    footer->setFixedHeight(48);

    auto *footerLayout = new QHBoxLayout(footer);
    footerLayout->setContentsMargins(24, 8, 24, 8);

    auto *offlineLabel = new QLabel(
        "If SortPilot helped you, Consider supporting its development."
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

        QPushButton:hover {
            background-color: #242C3C;
        }

        QFrame#footer {
            background-color: #19202D;
            border-top: 1px solid #3F4859;
        }
    )");
}
