#include <QApplication>
#include "mainwindow.h"

// Qt 应用入口，初始化主窗口并进入事件循环。
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}
