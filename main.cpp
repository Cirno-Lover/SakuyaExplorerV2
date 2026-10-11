// SakuyaExplorerV2: Human Made Edition
// Or, The Terry-File. Because Terry Davis.
#include <QApplication>

#include "MainWindow.h"
#include "TerryFile.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow mainWin;
    mainWin.show();
    TerryFile tf;
    tf.show();
    return app.exec();
}
