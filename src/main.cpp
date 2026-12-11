#include "MainWindow.h"
#include <QApplication>
int main(int argc, char **argv) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("Roblox Studio Lite");
    QApplication::setOrganizationName("CodeForge");
    app.setStyle("Fusion");
    MainWindow w;
    w.show();
    if (argc > 1) w.openProject(QString::fromLocal8Bit(argv[1]));
    return app.exec();
}
