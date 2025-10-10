# Linux ROS Visual Tools 技术说明文档

本项目聚合了两个 ROS Catkin 工作区与一个独立 Qt 工具：
- `qt_ws/qt_ws`：主要为 Qt + ROS 示例/人机界面包
- `robot_control`：机器人控制相关包（遥控、棋盘绘制、Gazebo 启动等）
- `sysros_tool`：独立的 Qt5 桌面工具（非 catkin），用于系统与 ROS 常用操作

本文档涵盖功能介绍、依赖、构建方法与运行示例，以及常见问题与改进建议。

---

## 1. 目录结构总览

- `qt_ws/qt_ws/`（Catkin 工作区）
  - `src/`
    - `demo04_ros_qt/`：Qt + ROS 示例（依赖 roscpp、rviz、sensor_msgs、cv_bridge、image_transport）
    - `robot_hmi/`：机器人 HMI（人机界面）示例（Qt5 Widgets + ROS 图像/话题）
    - `robot_one/`：精简的 Qt5 + roscpp 示例
    - `ros_qt_demo/`：Qt + ROS 模板/示例（带 README 指导如何改包名）
- `robot_control/`（Catkin 工作区）
  - `src/`
    - `ros_handle_control/`：
      - 可执行：`teleop_turtle`（手柄→小乌龟/twist）
      - 可执行：`draw_chessboard`（在 turtlesim 中绘制棋盘/线条）
      - `launch/`：`demo.launch`、`chess.launch`、`gazebo.launch`
    - `robot_control_ui/`：Qt5 Widgets + ROS UI（摄像头/话题可视化、控制入口）
    - `Serial/`：存在目录但未见 package.xml，功能不明（可能是串口小工具源码）
    - `racecar_ZJ/`：存在目录但未见 package.xml，功能不明
- `sysros_tool/`（独立 Qt5 CMake 工程）
  - 可执行：`sysros_tool`（系统文件浏览、进程管理、资源监控、QProcess 调用 ROS）

---

## 2. 快速构建与运行

### 2.1 独立 Qt 工具：sysros_tool

- 依赖：Qt5（Widgets, Concurrent, Network），ROS 非必须（通过 QProcess 调用）
- 构建与运行：
  ```bash
  cd /home/hao/linux_ros_visual_tools/sysros_tool
  ./try_build.sh
  # 或者手动
  mkdir -p build && cd build
  cmake -DCMAKE_BUILD_TYPE=Release ..
  make -j1
  ./src/sysros_tool
  ```
- 功能简介：
  - 系统：文件系统浏览
  - 进程：查看/结束进程，运行任意 Shell 命令
  - 资源：CPU、内存占用（读取 /proc）
  - ROS：一键启动/停止 roscore、执行 roslaunch/rostopic/rosrun（通过 QProcess）

提示：若从“ROS”页签执行命令失败，请确保启动本应用的终端已 `source /opt/ros/noetic/setup.bash` 及工作区 `devel/setup.bash`。

### 2.2 Catkin 工作区 A：qt_ws/qt_ws

- 依赖：ROS Noetic、Qt5（建议统一使用 Qt5；部分 package.xml 仍声明了 Qt4 依赖，仅作历史兼容）
- 构建：
  ```bash
  cd /home/hao/linux_ros_visual_tools/qt_ws/qt_ws
  source /opt/ros/noetic/setup.bash
  catkin_make -j1
  source devel/setup.bash
  ```
- 运行示例（部分包）：
  ```bash
  # 运行 demo04_ros_qt Qt 界面（可视化/图像/rviz 依赖）
  rosrun demo04_ros_qt demo04_ros_qt

  # 运行 robot_hmi Qt 界面
  rosrun robot_hmi robot_hmi

  # 运行 robot_one Qt 界面
  rosrun robot_one robot_one

  # 运行 ros_qt_demo 模板程序
  rosrun ros_qt_demo ros_qt_demo
  ```

### 2.3 Catkin 工作区 B：robot_control

- 依赖：ROS Noetic、turtlesim、joy（手柄）、Gazebo（可选）
- 构建：
  ```bash
  cd /home/hao/linux_ros_visual_tools/robot_control
  source /opt/ros/noetic/setup.bash
  catkin_make -j1
  source devel/setup.bash
  ```
- 运行：
  ```bash
  # 1) 手柄控制小乌龟（需要物理手柄 + joy_node）
  roslaunch ros_handle_control demo.launch
  # 说明：
  #  - 启动 turtlesim_node
  #  - 启动 joy_node（/joy）
  #  - 启动 teleop_turtle，可将 Joy 映射为 /turtle1/cmd_vel（基于命名推断）

  # 2) 在 turtlesim 中画棋盘（无需手柄）
  roslaunch ros_handle_control chess.launch width:=1000 height:=800

  # 3) 启动 Gazebo 空白世界并载入 ss.world（确保 Gazebo 已安装）
  roslaunch ros_handle_control gazebo.launch
  ```

---

## 3. 包级说明（功能/依赖/可执行/用法）

### 3.1 sysros_tool（独立 Qt5 CMake 项目）
- 功能：
  - 系统文件浏览、进程管理、资源监控
  - ROS 命令入口（roscore、roslaunch、rostopic/rosrun），通过 QProcess 执行
- 可执行：`sysros_tool`
- 构建：见 2.1
- 运行：`./src/sysros_tool`

### 3.2 demo04_ros_qt（qt_ws 工作区）
- 目的：Qt + ROS 综合示例（CMake 中启用 Qt5 的 Core/Gui/Widgets/Multimedia/Network 模块；依赖 roscpp、rviz、sensor_msgs、cv_bridge、image_transport）
- 依赖声明注意：`package.xml` 仍写有 `libqt4-dev` 和 `qt_build`，而 `CMakeLists.txt` 使用 Qt5；建议统一改为 Qt5
- 可执行：`demo04_ros_qt`
- 运行：`rosrun demo04_ros_qt demo04_ros_qt`

### 3.3 robot_hmi（qt_ws 工作区）
- 目的：机器人 HMI 示例（Qt5 Widgets + ROS 图像/话题可视化）
- 依赖：roscpp、rviz、sensor_msgs、cv_bridge、image_transport、Qt5 Widgets/Multimedia
- 可执行：`robot_hmi`
- 运行：`rosrun robot_hmi robot_hmi`

### 3.4 robot_one（qt_ws 工作区）
- 目的：最小化的 Qt5 + roscpp 示例
- 依赖：roscpp、rviz（链接声明）、Qt5 Widgets
- 可执行：`robot_one`
- 运行：`rosrun robot_one robot_one`

### 3.5 ros_qt_demo（qt_ws 工作区）
- 目的：Qt + ROS 模板/示例，带 README 讲解如何改名
- 依赖：声明中仍包含 `qt_build` 与 `libqt4-dev`（历史遗留），建议切换到 Qt5
- 可执行：`ros_qt_demo`
- 运行：`rosrun ros_qt_demo ros_qt_demo`

### 3.6 ros_handle_control（robot_control 工作区）
- 目的：手柄控制与 turtlesim/Gazebo 交互示例
- 依赖：`geometry_msgs`、`roscpp`、`rospy`、`sensor_msgs`、`turtlesim`
- 可执行：
  - `teleop_turtle`：预计订阅 `/joy`（sensor_msgs/Joy），发布 `/turtle1/cmd_vel`（geometry_msgs/Twist）到 turtlesim（基于命名推断）
  - `draw_chessboard`：向 turtlesim 绘制网格/棋盘图案（具体算法见源码）
- 启动：
  - `demo.launch`：turtlesim + joy_node + teleop_turtle（参数 `axis_linear`、`axis_angular` 控制映射轴）
  - `chess.launch`：可调画布尺寸（`width`、`height`），并运行 `draw_chessboard`
  - `gazebo.launch`：载入 `ss.world` 到 Gazebo 空白世界

### 3.7 robot_control_ui（robot_control 工作区）
- 目的：机器人控制/导航 UI（Qt5 + ROS 图像/话题）
- 依赖：roscpp、rviz、sensor_msgs、cv_bridge、image_transport、Qt5 Widgets/Multimedia
- 可执行：`robot_control_ui`
- 运行：`rosrun robot_control_ui robot_control_ui`

### 3.8 Serial（robot_control/src）与 racecar_ZJ（robot_control/src）
- 现状：目录存在，但未见 `package.xml` 与 CMake 清单（在当前视图中未提供）。
- 结论：可能非标准 ROS 包或信息不完整，暂无法给出构建与运行方式。

---

## 4. 依赖矩阵（简版）

- Qt5 模块：Widgets（全部 Qt UI 包）、Multimedia（部分包）、Network/Core/Gui（随 CMake 定义）
- ROS：roscpp、sensor_msgs、image_transport、cv_bridge、rviz（UI 可视化）、turtlesim、joy、gazebo_ros
- 系统：Gazebo（可选，用于 `gazebo.launch`）、手柄驱动（joy）

---

## 5. 常见问题与排查

1) Qt4 与 Qt5 混用
- 现象：`package.xml` 标注 `libqt4-dev` / `qt_build`，但 CMake 使用 `Qt5`，可能导致构建期查找/依赖不一致。
- 建议：统一到 Qt5。在 package.xml 中移除 Qt4 依赖，按需记录 `qtbase5-dev` 或直接不在 package.xml 声明系统包依赖，只在 CMake 中 `find_package(Qt5 ...)`。

2) RViz 链接/运行问题
- 确保已安装 `ros-noetic-rviz`，并正确 `source` 环境。

3) 手柄不可用
- `joy_node` 需要正确的设备权限（/dev/input/js*）。必要时添加 udev 规则或以具有权限的用户运行。
- 根据 `demo.launch` 中的 `axis_linear`、`axis_angular` 调整映射。

4) Gazebo 启动找不到 world
- `gazebo.launch` 通过 `$(find ros_handle_control)/ss.world` 引用，确认文件存在且 Gazebo 已安装。

5) ROS 环境未生效
- 每个新终端应先 `source /opt/ros/noetic/setup.bash`，再 `source <workspace>/devel/setup.bash`。

---

## 6. 改进建议

- 统一 Qt 版本：全面迁移到 Qt5，清理 package.xml 中的 Qt4/qt_build 遗留依赖；在 CMake 与 package.xml 保持一致。
- 完善缺失包清单：为 `Serial/` 与 `racecar_ZJ/` 提供 `package.xml` 与 `CMakeLists.txt`，或将其移出 `src/` 以免混淆。
- 增加说明文档：各包提供功能 README、主要节点/话题说明与使用截图。
- 在 `sysros_tool` 中加入“ROS 环境设置”页：可配置需要 `source` 的脚本路径，自动拼装执行命令前缀，提升可靠性。

---

## 7. 参考运行清单（一键验证）

```bash
# A. 启动 sysros_tool（独立 Qt 工具）
cd /home/hao/linux_ros_visual_tools/sysros_tool && ./try_build.sh

# B. 构建并运行 qt_ws 示例
cd /home/hao/linux_ros_visual_tools/qt_ws/qt_ws
source /opt/ros/noetic/setup.bash && catkin_make -j1 && source devel/setup.bash
rosrun robot_one robot_one    # 或 robot_hmi / demo04_ros_qt / ros_qt_demo

# C. 构建并运行 robot_control 示例
cd /home/hao/linux_ros_visual_tools/robot_control
source /opt/ros/noetic/setup.bash && catkin_make -j1 && source devel/setup.bash
roslaunch ros_handle_control chess.launch         # turtlesim 绘图
# 或
roslaunch ros_handle_control demo.launch          # 手柄控制小乌龟
# 或
roslaunch ros_handle_control gazebo.launch        # 启动 Gazebo 空世界
```

如需更细的包内接口（话题/服务/参数）说明，请告知目标包名，我可以进一步解析源码与 UI .ui 文件，补充消息流与交互流程图。
