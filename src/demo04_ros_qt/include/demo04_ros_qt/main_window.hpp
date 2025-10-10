/**
 * @file /include/demo04_ros_qt/main_window.hpp
 *
 * @brief Qt based gui for demo04_ros_qt.
 *
 * @date November 2010
 **/
#ifndef demo04_ros_qt_MAIN_WINDOW_H
#define demo04_ros_qt_MAIN_WINDOW_H

/*****************************************************************************
** Includes
*****************************************************************************/

#include <QtWidgets/QMainWindow>
#include "ui_main_window.h"
#include "qnode.hpp"
#include "joystick.h"
#include "CCtrlDashBoard.h"
#include <QProcess>
#include <QComboBox>
#include "qrviz.hpp"
#include <QDebug>
#include <QSpinBox>
#include <vector>
#include "mypaint.hpp"
#include "dashboard.h"
#include "audio_widget.h"
//#include "loginwidget.hpp"

/*****************************************************************************
** Namespace
*****************************************************************************/

namespace demo04_ros_qt {

struct MyPose{
    double x;
    double y;
    double z;
};

/*****************************************************************************
** Interface [MainWindow]
*****************************************************************************/
/**
 * @brief Qt central, all operations relating to the view part here.
 */
class MainWindow : public QMainWindow {
Q_OBJECT

public:
	MainWindow(int argc, char** argv, QWidget *parent = 0);
	~MainWindow();
    enum {
      upleft = 0,
      up,
      upright,
      left,
      stop,
      right,
      downleft,
      down,
      downright
    };
    enum LogLevel {
             Debug,
             Info,
             Warn,
             Error,
             Fatal
     };
//    enum DashBoard::Gear
//    {
//      kGear_1 = 1,
//      kGear_2,
//      kGear_3,
//      kGear_4,
//      kGear_5,
//      kGear_6,
//      kGear_7,
//      kGear_8,
//      kGear_D,
//      kGear_N,
//      kGear_P,
//      kGear_R
//    };

	void ReadSettings(); // Load up qt program settings at startup
	void WriteSettings(); // Save qt program settings when closing

	void closeEvent(QCloseEvent *event); // Overloaded function
	void showNoMasterMessage();

    //创建虚拟摇杆
    JoyStick *rock_widget;
    //创建速度仪表盘
//    CCtrlDashBoard *speed_x_dashboard;
//    CCtrlDashBoard *speed_y_dashboard;
    DashBoard *speed_x_dashboard;
    DashBoard *speed_y_dashboard;

    //一键打开launch文件
    QProcess *process_gazebo;
    QProcess *process_navigation;
    //创建rviz对象
    qrviz *myrviz;
    qrviz *myrviz_2;
    qrviz *myrviz_3;
    //rviz图层
    QComboBox *fix_box;
    QSpinBox *Cell_Count_Box;
    QComboBox *Grid_Color_Box;
    QComboBox *Laser_Topic_Box;
    QComboBox *Map_Topic_Box;
    QComboBox *Map_Color_Scheme_Box;
    QComboBox *Path_Topic_Box;
    QComboBox *Path_Color_Box;
    QComboBox *Global_CostMap_Topic_box;
    QComboBox *GlobalMapColorScheme_box;
    QComboBox *Global_Planner_Topic_box;
    QComboBox *Global_Planner_Color_box;
    QComboBox *Local_CostMap_Topic_box;
    QComboBox *LocalMapColorScheme_box;
    QComboBox *Local_Planner_Topic_box;
    QComboBox *Local_Planner_Color_box;
    QComboBox *Marker_Topic_box;
    // 登录界面类的对象作为指针
//    LoginWidget *m_log;
    //编辑地图
//    static MyPaint *mypaint;
//    bool isOpen = false;
    //创建语音识别窗体
    Audio_Widget audio_widget;
    //显示时间
    QTimer *m_timerCurrentTime;

public Q_SLOTS:
	/******************************************
	** Auto-connections (connectSlotsByName())
	*******************************************/
	void on_actionAbout_triggered();
	void on_button_connect_clicked(bool check );
	void on_checkbox_use_environment_stateChanged(int state);

    /******************************************
    ** Manual connections
    *******************************************/
    void updateLoggingView(); // no idea why this can't connect automatically

    //连接horizonSlider和lineEdit
    void slot_horizonSlider_lineEdit_linear(int);
    void slot_horizonSlider_lineEdit_raw(int);
    void slot_lineEdit_horizonSlider_linear(QString);
    void slot_lineEdit_horizonSlider_raw(QString);
    //显示话题
    void initTopicList();
    void slot_refresh_topic();
    //速度控制
    void slot_cmd_control();
    //仪表盘连接
    void slot_update_dashboard(float,float);
    //一键停止
    void slot_cmd_stop();
    //虚拟摇杆控制
    void slot_rockKeyChange(int);
    //订阅图像
    void slot_update_image(QImage);
    void slot_sub_image();
    //一键打开launch文件
    void slot_open_process_gazebo();
    void slot_open_process_navigation();
    //一键关闭launch文件
    void slot_close_process_gazebo();
    void slot_close_process_navigation();
    //设置rviz的fixedframe
    void slot_treewidget_value_change(QString);
    //连接Grid_Check
    void slot_display_grid(int);
    //TF
    void slot_display_tf(int);
    //LaserScan
    void slot_display_laserscan(int);
    //RobotModel
    void slot_display_robotmodel(int);
    //Map
    void slot_display_map(int);
    //Path
    void slot_display_path(int);
    //Marker
    void slot_display_marker(int);
    //set_start_btn
    void slot_set_start_pose();
    //set_goal_btn
    void slot_set_goal_pose();
    //global map
    void slot_display_global_map(int);
    //local map
    void slot_display_local_map(int);
    //坐标
    void slot_update_pose(double,double,double);
    //返航
    void slot_set_return_pose();
    void slot_return_pose();
    //A101-A114的导航点设置
    void slot_update_onepoint_nav_pos(double,double,double);
    void slot_on_onepoint_nav_btn_clicked();
//    void slot_A101_btn_clicked();
//    void slot_A102_btn_clicked();
//    void slot_A103_btn_clicked();
//    void slot_A104_btn_clicked();
//    void slot_A105_btn_clicked();
//    void slot_A106_btn_clicked();
//    void slot_A107_btn_clicked();
//    void slot_A108_btn_clicked();
//    void slot_A109_btn_clicked();
//    void slot_A110_btn_clicked();
//    void slot_A111_btn_clicked();
//    void slot_A112_btn_clicked();
//    void slot_A113_btn_clicked();
//    void slot_A114_btn_clicked();
    //多点巡航
    void on_start_points_nav_btn_clicked();
    void on_stop_nav_points_btn_clicked();
    void on_next_nav_points_btn_clicked();
//    void on_back_nav_points_btn_clicked();
    void slot_update_points_nav_pos(double,double,double);
    void on_checkBox_nav_next_flag_stateChanged(int arg1);
    //编辑地图
    void on_edit_map_btn_clicked();
    //电池电量
    void slot_update_power(float);
    //语音识别
    void slot_robot_audio(QString);

private:
	Ui::MainWindowDesign ui;
	QNode qnode;
};

}  // namespace demo04_ros_qt

#endif // demo04_ros_qt_MAIN_WINDOW_H
