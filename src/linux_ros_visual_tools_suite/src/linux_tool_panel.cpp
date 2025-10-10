#include "linux_ros_visual_tools_suite/linux_tool_panel.h"
#include "linux_ros_visual_tools_suite/process_pane.h"
#include <QVBoxLayout>

LinuxToolPanel::LinuxToolPanel(QWidget* parent)
    : ModuleBase(tr("Linux 工具"), parent) {
    auto* v = qobject_cast<QVBoxLayout*>(layout());
    v->addWidget(new ProcessPane(tr("sysros_tool"), "/home/hao/linux_ros_visual_tools/sysros_tool/build/src/sysros_tool", this));
    v->addWidget(new ProcessPane(tr("串口工具 (serailDemo)"), "rosrun serailDemo serailDemo", this));
}
