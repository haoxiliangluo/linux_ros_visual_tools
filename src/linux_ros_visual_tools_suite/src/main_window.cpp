#include "linux_ros_visual_tools_suite/main_window.h"
#include "linux_ros_visual_tools_suite/ros_suite_panel.h"
#include "linux_ros_visual_tools_suite/linux_tool_panel.h"
#include <QTabWidget>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    auto* tabs = new QTabWidget(this);
    setCentralWidget(tabs);

    tabs->addTab(new RosSuitePanel(this), tr("ROS 套件"));
    tabs->addTab(new LinuxToolPanel(this), tr("Linux 工具"));

    setWindowTitle(tr("Linux ROS Visual Tools Suite"));
    resize(1200, 800);
}
