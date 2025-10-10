<<<<<<< HEAD
# linux_ros_tool
no
=======
# SysROS 工具

一个基于 Qt5 Widgets 的轻量桌面工具，集成：
- 系统文件浏览
- 进程列表 / 结束进程 / 运行命令
- CPU/内存资源监控
- ROS 面板：启动 roscore、运行 roslaunch / rostopic 等

## 依赖
- Qt 5 (Widgets, Concurrent, Network)
- 可选：ROS Noetic（如果你需要运行 roscore/roslaunch/rostopic）

## 构建
```bash
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
./sysros_tool
```

如果你想在 CMake 中链接 roscpp（不是必须）：
```bash
cmake -DENABLE_ROS_INTEGRATION=ON -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
```

注意：默认使用 QProcess 调用 ROS 命令，不依赖 catkin 或 roscpp。这样不会和你的 catkin 工作区产生 ABI 冲突。

## 使用
- “系统”页签查看文件系统。
- “进程”页签刷新和结束进程，底部可以直接运行任意 shell 命令。
- “资源”页签显示 CPU/内存占用。
- “ROS”页签：
  - 启动 roscore / 结束 roscore。
  - 在“roslaunch”输入框填入 `包名 文件.launch [参数]` 并点击按钮。
  - 在“rostopic/rosrun”输入框直接输入完整命令，例如 `rostopic list`、`rostopic hz /camera/rgb/image_raw`。

## 后续可扩展
- 集成 rosnode/rosparam 列表与操作
- 订阅 / 可视化部分主题（通过 Qt + image_transport 或嵌入 rviz）
- 保存/载入会话配置
>>>>>>> chore: initial import of linux_ros_visual_tools (exclude build/devel)
