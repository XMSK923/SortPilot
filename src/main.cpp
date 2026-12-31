
#include <QApplication>
#include <QFontDatabase>
#include <QDebug>
#include <QScreen>
#include <QFile>


#include "ui/main_window.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Load the application-wide stylesheet.
    QFile styleFile(":/styles/dark_theme.qss");

    if (styleFile.open(QFile::ReadOnly | QFile::Text))
    {
        const QString styleSheet =
            QString::fromUtf8(styleFile.readAll());

        app.setStyleSheet(styleSheet);
        styleFile.close();
    }
    else
    {
        qWarning() << "Could not load dark_theme.qss:"
                << styleFile.errorString();
    }

    // Load application fonts
    const int monaSansId =
        QFontDatabase::addApplicationFont(":/fonts/MonaSans.ttf");

    const int commissionerId =
        QFontDatabase::addApplicationFont(":/fonts/Commissioner.ttf");

    const int sourceCodeProId =
        QFontDatabase::addApplicationFont(":/fonts/SourceCodePro.ttf");

    qDebug() << "Mona Sans:" << QFontDatabase::applicationFontFamilies(monaSansId);
    qDebug() << "Commissioner:" << QFontDatabase::applicationFontFamilies(commissionerId);
    qDebug() << "Source Code Pro:" << QFontDatabase::applicationFontFamilies(sourceCodeProId);

    if (monaSansId == -1 ||
        commissionerId == -1 ||
        sourceCodeProId == -1)
    {
        qWarning() << "One or more application fonts failed to load.";
    }

    app.setFont(QFont("Commissioner"));

    qDebug() << "CHECK 1: Before MainWindow";
    MainWindow window;
    qDebug() << "CHECK 2: After MainWindow";

    // Center the window using its frame dimensions
    if (QScreen *screen = QGuiApplication::primaryScreen())
    {
        const QRect available = screen->availableGeometry();
        const QSize frameSize = window.frameGeometry().size();

        window.move(
            available.center().x() - frameSize.width() / 2,
            available.center().y() - frameSize.height() / 2
        );
    }
    qDebug() << "CHECK 3: Before showing window";
    window.show();
    qDebug() << "CHECK 4: After showing window";

    return app.exec();
}
