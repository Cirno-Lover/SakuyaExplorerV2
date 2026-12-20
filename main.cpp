// SakuyaExplorerV2: Human Made Edition
// Or, The Terry-File. Because Terry Davis.
// Made by Cirno Lover
#include <QApplication>

#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow mainWin(argv);
    mainWin.show();
    return app.exec();
}
