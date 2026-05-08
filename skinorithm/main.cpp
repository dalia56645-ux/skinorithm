#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Skinorithm");
    app.setOrganizationName("Egypt Edition");

    // Smooth font rendering
    app.setFont(QFont("Segoe UI", 10));

    MainWindow w;
    w.show();
    return app.exec();
}
