#include "linux_ros_visual_tools_suite/ros_suite_panel.h"
#include "linux_ros_visual_tools_suite/process_pane.h"
#include <QVBoxLayout>

RosSuitePanel::RosSuitePanel(QWidget* parent)
    : ModuleBase(tr("ROS 套件"), parent) {
    auto* v = qobject_cast<QVBoxLayout*>(layout());
    // Qt + ROS UIs
    v->addWidget(new ProcessPane("demo04_ros_qt", "rosrun demo04_ros_qt demo04_ros_qt", this));
    v->addWidget(new ProcessPane("robot_hmi", "rosrun robot_hmi robot_hmi", this));
    v->addWidget(new ProcessPane("robot_one", "rosrun robot_one robot_one", this));
}
