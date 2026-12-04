#include <QApplication>
#include <QFile>

#include "MainWindow.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("ProjectFlow");

    app.setStyle("Fusion");

    QFile styleFile(":/style.qss");

    if (styleFile.open(
            QIODevice::ReadOnly |
            QIODevice::Text
        )) {

        app.setStyleSheet(
            QString::fromUtf8(styleFile.readAll())
        );
    }

    MainWindow window;

    window.show();

    return app.exec();
}