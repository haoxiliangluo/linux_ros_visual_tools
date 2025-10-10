#include "mainwindow.h"
#include <QTabWidget>
#include "system_panel.h"
#include "process_panel.h"
#include "resource_panel.h"
#include "ros_panel.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    auto* tabs = new QTabWidget(this);
    setCentralWidget(tabs);

    // Tab 顺序与 README 描述保持一致。
    tabs->addTab(new SystemPanel(this), tr("系统"));
    tabs->addTab(new ProcessPanel(this), tr("进程"));
    tabs->addTab(new ResourcePanel(this), tr("资源"));
    tabs->addTab(new RosPanel(this), tr("ROS"));

    setWindowTitle(tr("SysROS 工具"));
    resize(1100, 700);
}
