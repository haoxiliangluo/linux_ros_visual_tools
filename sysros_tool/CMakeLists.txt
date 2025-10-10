cmake_minimum_required(VERSION 3.10)
project(sysros_tool LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(ENABLE_ROS_INTEGRATION "Build with roscpp & catkin (OFF = use QProcess only)" OFF)

find_package(Qt5 REQUIRED COMPONENTS Widgets Concurrent Network Charts)

if(ENABLE_ROS_INTEGRATION)
  find_package(catkin REQUIRED COMPONENTS roscpp std_msgs rosgraph_msgs)
  catkin_package()
  add_definitions(-DENABLE_ROS_INTEGRATION)
endif()

add_subdirectory(src)

install(DIRECTORY resources DESTINATION share/${PROJECT_NAME})
