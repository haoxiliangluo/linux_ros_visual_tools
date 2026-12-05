# linux_ros_visual_tools — Linux 下的 ROS 开发辅助工具箱

目标：在 Linux 上做 ROS 开发时，把串口调试、进程管理、资源监控、文件浏览这些零散操作收进一个 Qt 界面，省去在多个工具之间来回切换的麻烦。

> 本 README 曾经误从 `robot_control` 仓库复制，内容（手柄控制 / 串口 / 控制 UI）与本项目不符，现已更正。

## 组成

| 路径 | 说明 |
|---|---|
| `src/linux_ros_visual_tools_suite/` | 自研整合面板（catkin 包）：串口、资源监控、文件浏览、Linux 工具、进程、ROS 六个 panel |
| `src/robot_hmi/` | 机器人 HMI 示例，内嵌 RViz（`qrviz`） |
| `src/demo04_ros_qt/` | Qt + ROS 示例包（roscpp、rviz、sensor_msgs、cv_bridge、image_transport） |
| `sysros_tool/` | 独立的 Qt5 桌面工具（非 catkin）：系统 / 进程 / 资源 / ROS 四个面板，通过 QProcess 调用 ROS 命令 |
| `TECHNICAL_GUIDE.md` | 技术说明：目录结构、依赖矩阵、构建步骤、常见问题、改进建议 |

## 状态

实验阶段。示例包（`demo04_ros_qt`、`robot_hmi`）与自研 suite 并存，尚未整合为单一可运行工具；目前较完整的实现是 `sysros_tool`。

## 构建

- catkin 包：放入工作空间 `src/` 后 `catkin_make`
- `sysros_tool`：纯 CMake 构建，不依赖 catkin，步骤见 `sysros_tool/README.md`

详细步骤与依赖矩阵见 `TECHNICAL_GUIDE.md`。

## 已知问题

- `CMakeLists.txt.user` 是 Qt Creator 本机配置，误入版本库
