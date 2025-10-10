#include <QApplication>
#include <ros/ros.h>
#include "linux_ros_visual_tools_suite/main_window.h"

int main(int argc, char** argv){
  ros::init(argc, argv, "linux_ros_visual_tools_suite");
  QApplication app(argc, argv);
  MainWindow w;
  w.show();
  return app.exec();
}
