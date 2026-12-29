#include <QApplication>
#include <QLabel>
#include <QMainWindow>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;

    window.setWindowTitle("SortPilot");
    window.resize(1000, 650);

    QLabel *label = new QLabel("Welcome to SortPilot!");

    label->setAlignment(Qt::AlignCenter);

    window.setCentralWidget(label);

    window.show();

    return app.exec();
}
