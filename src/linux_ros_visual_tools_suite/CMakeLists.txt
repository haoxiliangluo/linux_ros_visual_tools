cmake_minimum_required(VERSION 3.0.2)
project(linux_ros_visual_tools_suite)

find_package(catkin REQUIRED COMPONENTS roscpp)
find_package(Qt5 REQUIRED COMPONENTS Widgets)

catkin_package()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

add_executable(${PROJECT_NAME}
  src/main.cpp
  src/main_window.cpp
  src/process_pane.cpp
  src/ros_suite_panel.cpp
  src/linux_tool_panel.cpp
  src/module_base.cpp
  include/linux_ros_visual_tools_suite/main_window.h
  include/linux_ros_visual_tools_suite/module_base.h
  include/linux_ros_visual_tools_suite/process_pane.h
  include/linux_ros_visual_tools_suite/ros_suite_panel.h
  include/linux_ros_visual_tools_suite/linux_tool_panel.h
)

target_include_directories(${PROJECT_NAME} PRIVATE include ${catkin_INCLUDE_DIRS})

target_link_libraries(${PROJECT_NAME}
  Qt5::Widgets
  ${catkin_LIBRARIES}
)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
