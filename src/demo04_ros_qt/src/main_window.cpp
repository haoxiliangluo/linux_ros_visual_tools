/**
 * @file /src/main_window.cpp
 *
 * @brief Implementation for the qt gui.
 *
 * @date February 2011
 **/
/*****************************************************************************
** Includes
*****************************************************************************/

#include <QtGui>
#include <QMessageBox>
#include <iostream>
#include "../include/demo04_ros_qt/main_window.hpp"

/*****************************************************************************
** Namespaces
*****************************************************************************/

namespace demo04_ros_qt {

using namespace Qt;

//单点导航储存 14个
std::vector<MyPose> single_nav_goals(14);

//多点导航存储
std::vector<MyPose> points_nav_goals;

/*****************************************************************************
** Implementation [MainWindow]
*****************************************************************************/

MainWindow::MainWindow(int argc, char** argv, QWidget *parent)
	: QMainWindow(parent)
	, qnode(argc,argv)
{
	ui.setupUi(this); // Calling this incidentally connects all ui's triggers to on_...() callbacks in this class.
    QObject::connect(ui.actionAbout_Qt, SIGNAL(triggered(bool)), qApp, SLOT(aboutQt())); // qApp is a global variable for the application

//    ReadSettings();
	setWindowIcon(QIcon(":/images/icon.png"));
	ui.tab_manager->setCurrentIndex(0); // ensure the first tab is showing - qt-designer should have this already hardwired, but often loses it (settings?).
    QObject::connect(&qnode, SIGNAL(rosShutdown()), this, SLOT(close()));

	/*********************
	** Logging
	**********************/
	ui.view_logging->setModel(qnode.loggingModel());
    QObject::connect(&qnode, SIGNAL(loggingUpdated()), this, SLOT(updateLoggingView()));

    /*********************
    ** Auto Start
    **********************/
    if ( ui.checkbox_remember_settings->isChecked() ) {
        on_button_connect_clicked(true);
    }

    //登陆设置
//    m_log = new LoginWidget();
//    m_log->show();
//    connect(m_log,&LoginWidget::login,this,&MainWindow::show);

    //窗体大小
    this->resize(1200,800);

    //connect 功能选择
    //开始
    connect(ui.btn_start,&QPushButton::clicked,[=](){
        ui.tab_manager->setCurrentIndex(0);
    });
    //运动控制
    connect(ui.btn_control,&QPushButton::clicked,[=](){
        ui.tab_manager->setCurrentIndex(1);
    });
    //打开rviz
    connect(ui.btn_rviz,&QPushButton::clicked,[=](){
        ui.tab_manager->setCurrentIndex(2);
    });
    //查看话题
    connect(ui.btn_topic,&QPushButton::clicked,[=](){
        ui.tab_manager->setCurrentIndex(3);
    });
    //单点导航
    connect(ui.btn_set_one_point,&QPushButton::clicked,[=](){
        ui.tab_manager->setCurrentIndex(4);
    });
    //单点查看
    connect(ui.btn_get_one_point,&QPushButton::clicked,[=](){
        ui.tab_manager->setCurrentIndex(5);
    });
    //多点巡航
    connect(ui.btn_set_points,&QPushButton::clicked,[=](){
        ui.tab_manager->setCurrentIndex(6);
    });
    //多点查看
    connect(ui.btn_get_points,&QPushButton::clicked,[=](){
        ui.tab_manager->setCurrentIndex(7);
    });
    //编辑地图
//    connect(ui.edit_map_btn,&QPushButton::clicked,[=](){
//        ui.tab_manager->setCurrentIndex(8);
//    });
    //语音识别
    connect(ui.btn_audio,&QPushButton::clicked,this,[=](){
//        audio_widget = new Audio_Widget();
//        audio_widget->resize(400,300);
//        audio_widget->show();
        audio_widget.resize(400,300);
        audio_widget.show();
    });


    //创建虚拟摇杆
    rock_widget = new JoyStick(ui.JoyStick_widget);
    rock_widget->show();
    rock_widget->resize(180,180);
    rock_widget->move(10,10);

    //创建速度仪表盘，自定义的仪表盘样式
//    speed_x_dashboard = new CCtrlDashBoard(ui.widget_x_dashboard);
//    speed_y_dashboard = new CCtrlDashBoard(ui.widget_y_dashboard);
    speed_x_dashboard = new DashBoard(ui.widget_x_dashboard);
    speed_y_dashboard = new DashBoard(ui.widget_y_dashboard);
    speed_x_dashboard->setGeometry(ui.widget_x_dashboard->rect());
    speed_y_dashboard->setGeometry(ui.widget_y_dashboard->rect());
//    speed_x_dashboard->setValue(0);
//    speed_y_dashboard->setValue(0);
    speed_x_dashboard->set_speed(0);
    speed_y_dashboard->set_speed(0);

    //用于登陆界面
    //连接horizonSlider和lineEdit
    connect(ui.horizontalSlider_linear,&QSlider::valueChanged,this,&MainWindow::slot_horizonSlider_lineEdit_linear);
    connect(ui.horizontalSlider_raw,&QSlider::valueChanged,this,&MainWindow::slot_horizonSlider_lineEdit_raw);
    connect(ui.lineEdit_linear,&QLineEdit::textChanged,this,&MainWindow::slot_lineEdit_horizonSlider_linear);
    connect(ui.lineEdit_raw,&QLineEdit::textChanged,this,&MainWindow::slot_lineEdit_horizonSlider_raw);

    //刷新话题列表
    connect(ui.btn_refresh_topic,&QPushButton::clicked,this,&MainWindow::slot_refresh_topic);
    //速度控制
    connect(ui.btn_u,&QPushButton::clicked,this,&MainWindow::slot_cmd_control);
    connect(ui.btn_i,&QPushButton::clicked,this,&MainWindow::slot_cmd_control);
    connect(ui.btn_o,&QPushButton::clicked,this,&MainWindow::slot_cmd_control);
    connect(ui.btn_j,&QPushButton::clicked,this,&MainWindow::slot_cmd_control);
    connect(ui.btn_l,&QPushButton::clicked,this,&MainWindow::slot_cmd_control);
    connect(ui.btn_m,&QPushButton::clicked,this,&MainWindow::slot_cmd_control);
    connect(ui.btn_dou,&QPushButton::clicked,this,&MainWindow::slot_cmd_control);
    connect(ui.btn_ju,&QPushButton::clicked,this,&MainWindow::slot_cmd_control);
    //仪表盘连接
    connect(&qnode,&QNode::speed_vel,this,&MainWindow::slot_update_dashboard);
    //一键停止
    connect(ui.btn_stop,&QPushButton::clicked,this,&MainWindow::slot_cmd_stop);
    //虚拟摇杆控制
//    connect(rock_widget, SIGNAL(keyNumchanged(int)), this,SLOT(slot_rockKeyChange(int)));
    connect(rock_widget,&JoyStick::keyNumchanged,this,&MainWindow::slot_rockKeyChange);
    //订阅图像话题
    connect(&qnode,&QNode::image_val,this,&MainWindow::slot_update_image);
    connect(ui.btn_image,&QPushButton::clicked,this,&MainWindow::slot_sub_image);
    //一键打开launch文件
//    connect(ui.btn_gazebo,&QPushButton::clicked,this,&MainWindow::slot_open_process_gazebo);
//    connect(ui.btn_navigation,&QPushButton::clicked,this,&MainWindow::slot_open_process_navigation);
    //一键关闭launch文件
//    connect(ui.btn_close_gazebo,&QPushButton::clicked,this,&MainWindow::slot_close_process_gazebo);
//    connect(ui.btn_close_navigation,&QPushButton::clicked,this,&MainWindow::slot_close_process_navigation);
    //set_start_btn
    connect(ui.set_start_btn,&QPushButton::clicked,this,&MainWindow::slot_set_start_pose);
    //set_goal_btn
    connect(ui.set_goal_btn,&QPushButton::clicked,this,&MainWindow::slot_set_goal_pose);
    //坐标
    connect(&qnode,&QNode::position,this,&MainWindow::slot_update_pose);
    //返航
    connect(ui.set_return_pose,&QPushButton::clicked,this,&MainWindow::slot_set_return_pose);
    connect(ui.return_pose,&QPushButton::clicked,this,&MainWindow::slot_return_pose);

    //A101-A114的导航点设置
    connect(&qnode,&QNode::position_one_point,this,&MainWindow::slot_update_onepoint_nav_pos);
    connect(ui.onepoint_nav_btn,&QPushButton::clicked,this,&MainWindow::slot_on_onepoint_nav_btn_clicked);
//    connect(ui.btn_A101,&QPushButton::clicked,this,&MainWindow::slot_A101_btn_clicked);
    connect(ui.btn_A101,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[0].x,single_nav_goals[0].y,single_nav_goals[0].z);
    });
    connect(ui.btn_A102,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[1].x,single_nav_goals[1].y,single_nav_goals[1].z);
    });
    connect(ui.btn_A103,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[2].x,single_nav_goals[2].y,single_nav_goals[2].z);
    });
    connect(ui.btn_A104,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[3].x,single_nav_goals[3].y,single_nav_goals[3].z);
    });
    connect(ui.btn_A105,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[4].x,single_nav_goals[4].y,single_nav_goals[4].z);
    });
    connect(ui.btn_A106,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[5].x,single_nav_goals[5].y,single_nav_goals[5].z);
    });
    connect(ui.btn_A107,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[6].x,single_nav_goals[6].y,single_nav_goals[6].z);
    });
    connect(ui.btn_A108,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[7].x,single_nav_goals[7].y,single_nav_goals[7].z);
    });
    connect(ui.btn_A109,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[8].x,single_nav_goals[8].y,single_nav_goals[8].z);
    });
    connect(ui.btn_A110,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[9].x,single_nav_goals[9].y,single_nav_goals[9].z);
    });
    connect(ui.btn_A111,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[10].x,single_nav_goals[10].y,single_nav_goals[10].z);
    });
    connect(ui.btn_A112,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[11].x,single_nav_goals[11].y,single_nav_goals[11].z);
    });
    connect(ui.btn_A113,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[12].x,single_nav_goals[12].y,single_nav_goals[12].z);
    });
    connect(ui.btn_A114,&QPushButton::clicked,[=](){
        qnode.set_goal(single_nav_goals[13].x,single_nav_goals[13].y,single_nav_goals[13].z);
    });
    //多点导航
    connect(ui.points_nav_btn,&QPushButton::clicked,[=](){
        myrviz_3->Set_points_nav_Pose();
    });
    connect(ui.start_points_nav_btn,&QPushButton::clicked,this,&MainWindow::on_start_points_nav_btn_clicked);
    connect(ui.stop_nav_points_btn,&QPushButton::clicked,this,&MainWindow::on_stop_nav_points_btn_clicked);
    connect(ui.next_nav_points_btn,&QPushButton::clicked,this,&MainWindow::on_next_nav_points_btn_clicked);
    connect(&qnode,&QNode::points_nav_position,this,&MainWindow::slot_update_points_nav_pos);
    connect(ui.checkBox_nav_next_flag,&QCheckBox::stateChanged,this,&MainWindow::on_checkBox_nav_next_flag_stateChanged);
    //电池电量
    connect(&qnode,&QNode::power_vel,this,&MainWindow::slot_update_power);
    //编辑地图
//    connect(ui.edit_map_btn,&QPushButton::clicked,this,&MainWindow::on_edit_map_btn_clicked);
//    connect(ui.edit_map_btn,&QPushButton::clicked,[=](){
//        MyPaint *mypaint = new MyPaint();
//        mypaint->show();
//        qDebug()<<"edit_map_btn is used!";
//    });
    //语音识别
    connect(&audio_widget,&Audio_Widget::robot_start,this,&MainWindow::slot_robot_audio);
    //时间显示
    //时间动态显示
    m_timerCurrentTime = new QTimer;
    m_timerCurrentTime->setInterval(100);
    m_timerCurrentTime->start();
    connect(m_timerCurrentTime, &QTimer::timeout, [=]() {
      ui.label_time->setText(
                  QDateTime::currentDateTime().toString("  hh:mm:ss  "));
    });

    //设置按钮图标
    ui.set_start_btn->setIcon(QIcon(":/images/SetInitialPose.png"));
    ui.set_goal_btn->setIcon(QIcon(":/images/SetGoal.png"));
    ui.set_return_pose->setIcon(QIcon(":/images/set_return.png"));
    ui.return_pose->setIcon(QIcon(":/images/return.png"));
//    ui.label_52->setIcon(QIcon(":/images/power.png"));
    ui.label_52->setPixmap(QPixmap(":/images/power.png"));
//    ui.label_54->setIcon(QIcon(":/images/power-v.png"));
    ui.label_54->setPixmap(QPixmap(":/images/power-v.png"));
//    ui.widget->setWindowTitle("单点导航");
    //设置单点导航的单选按钮可取消选中
//    ui.rad_A101->setAutoExclusive(false);
//    ui.rad_A102->setAutoExclusive(false);
//    ui.rad_A103->setAutoExclusive(false);
//    ui.rad_A104->setAutoExclusive(false);
//    ui.rad_A105->setAutoExclusive(false);
//    ui.rad_A106->setAutoExclusive(false);
//    ui.rad_A107->setAutoExclusive(false);
//    ui.rad_A108->setAutoExclusive(false);
//    ui.rad_A109->setAutoExclusive(false);
//    ui.rad_A110->setAutoExclusive(false);
//    ui.rad_A111->setAutoExclusive(false);
//    ui.rad_A112->setAutoExclusive(false);
//    ui.rad_A113->setAutoExclusive(false);
//    ui.rad_A114->setAutoExclusive(false);

    











    //打开rviz
//    ui.treeWidget->setWindowTitle("Display");
//    ui.treeWidget->setWindowIcon(QIcon(":/images/Displays.svg"));
    //header
    ui.treeWidget->setHeaderLabels(QStringList()<<"key"<<"value");
    ui.treeWidget->setHeaderHidden(true);
    //global options
    QTreeWidgetItem *Global = new QTreeWidgetItem(QStringList()<<"Global Options");
    Global->setIcon(0,QIcon(":/images/options.png"));
    ui.treeWidget->addTopLevelItem(Global);
    Global->setExpanded(true);
    //FixFrame
    QTreeWidgetItem *Fixed_frame = new QTreeWidgetItem(QStringList()<<"Fixed Frame");
    fix_box = new QComboBox();
    fix_box->addItem("map");
    fix_box->setMaximumWidth(150);
    fix_box->setEditable(true);
    connect(fix_box,&QComboBox::currentTextChanged,this,&MainWindow::slot_treewidget_value_change);
    Global->addChild(Fixed_frame);
    ui.treeWidget->setItemWidget(Fixed_frame,1,fix_box);
    //Grid
    QTreeWidgetItem *Grid = new QTreeWidgetItem(QStringList()<<"Grid");
    //设置图标
    Grid->setIcon(0,QIcon(":/images/Grid.png"));
    //checkbox
    QCheckBox *Grid_Check = new QCheckBox();
//    Grid_Check->setChecked(true);
    connect(Grid_Check,&QCheckBox::stateChanged,this,&MainWindow::slot_display_grid);
    //添加top节点
    ui.treeWidget->addTopLevelItem(Grid);
    //添加checkbox
    ui.treeWidget->setItemWidget(Grid,1,Grid_Check);
    //设置grid默认展开状态
    Grid->setExpanded(true);
    //添加Cell Count节点
    QTreeWidgetItem *Cell_Count = new QTreeWidgetItem(QStringList()<<"Plane Cell Count");
    Grid->addChild(Cell_Count);
    //CellCount添加SpinBox
    Cell_Count_Box = new QSpinBox();
    Cell_Count_Box->setValue(13);
    //设置Combox宽度
    Cell_Count_Box->setMaximumWidth(150);
    ui.treeWidget->setItemWidget(Cell_Count,1,Cell_Count_Box);
    //添加color子节点
    QTreeWidgetItem *Grid_Color = new QTreeWidgetItem(QStringList()<<"color");
    Grid->addChild(Grid_Color);
    //Color添加ComboBox
    Grid_Color_Box = new QComboBox();
    Grid_Color_Box->addItem("160:160:160");
    //设置Combox可编辑
    Grid_Color_Box->setEditable(true);
    //设置Combox宽度
    Grid_Color_Box->setMaximumWidth(150);
    ui.treeWidget->setItemWidget(Grid_Color,1,Grid_Color_Box);
    //TF ui
    QTreeWidgetItem *TF = new QTreeWidgetItem(QStringList()<<"TF");
    //设置图标
    TF->setIcon(0,QIcon(":/images/TF.png"));
    //checkbox
    QCheckBox *TF_Check = new QCheckBox();
    connect(TF_Check,&QCheckBox::stateChanged,this,&MainWindow::slot_display_tf);
    //向TreeWidget添加TF Top节点
    ui.treeWidget->addTopLevelItem(TF);
    //向TF添加CheckBox
    ui.treeWidget->setItemWidget(TF,1,TF_Check);
    //LaserScan
    QTreeWidgetItem *LaserScan = new QTreeWidgetItem(QStringList()<<"LaserScan");
    //设置图标
    LaserScan->setIcon(0,QIcon(":/images/LaserScan.png"));
    //checkbox
    QCheckBox *Laser_Check = new QCheckBox();
    connect(Laser_Check,&QCheckBox::stateChanged,this,&MainWindow::slot_display_laserscan);
    //向TreeWidget添加LaserScan Top节点
    ui.treeWidget->addTopLevelItem(LaserScan);
    //向LaserScan添加checkbox
    ui.treeWidget->setItemWidget(LaserScan,1,Laser_Check);
    //lasertopic
    QTreeWidgetItem *LaserTopic = new QTreeWidgetItem(QStringList()<<"Topic");
    Laser_Topic_Box = new QComboBox();
    Laser_Topic_Box->addItem("/scan");
    Laser_Topic_Box->setEditable(true);
    Laser_Topic_Box->setMaximumWidth(150);
    LaserScan->addChild(LaserTopic);
    ui.treeWidget->setItemWidget(LaserTopic,1,Laser_Topic_Box);
    //RobotModel
    QTreeWidgetItem *RobotModel = new QTreeWidgetItem(QStringList()<<"RobotModel");
    RobotModel->setIcon(0,QIcon(":/images/RobotModel.png"));
    //checkbox
    QCheckBox *RobotModel_Check = new QCheckBox();
    RobotModel_Check->setChecked(true);
    connect(RobotModel_Check,&QCheckBox::stateChanged,this,&MainWindow::slot_display_robotmodel);
    //向treewidget添加Robotmodel Top节点
    ui.treeWidget->addTopLevelItem(RobotModel);
    //向RobotModel添加checkbox
    ui.treeWidget->setItemWidget(RobotModel,1,RobotModel_Check);
    //Map
    QTreeWidgetItem *Map = new QTreeWidgetItem(QStringList()<<"Map");
    Map->setIcon(0,QIcon(":/images/Map.png"));
    //checkbox
    QCheckBox *Map_Check = new QCheckBox();
    Map_Check->setChecked(true);
    connect(Map_Check,&QCheckBox::stateChanged,this,&MainWindow::slot_display_map);
    //向treewidget添加Map Top节点
    ui.treeWidget->addTopLevelItem(Map);
    //向Map添加checkbox
    ui.treeWidget->setItemWidget(Map,1,Map_Check);
    //Map Topic
    QTreeWidgetItem *MapTopic = new QTreeWidgetItem(QStringList()<<"Topic");
    Map_Topic_Box = new QComboBox();
    Map_Topic_Box->addItem("/map");
    Map_Topic_Box->setEditable(true);
    Map_Topic_Box->setMaximumWidth(150);
    Map->addChild(MapTopic);
    ui.treeWidget->setItemWidget(MapTopic,1,Map_Topic_Box);
    //Map Color Scheme
    QTreeWidgetItem *MapColorScheme = new QTreeWidgetItem(QStringList()<<"Color Scheme");
    Map_Color_Scheme_Box = new QComboBox();
    Map_Color_Scheme_Box->addItem("map");
    Map_Color_Scheme_Box->addItem("costmap");
    Map_Color_Scheme_Box->addItem("raw");
    Map_Color_Scheme_Box->setMaximumWidth(150);
    Map->addChild(MapColorScheme);
    ui.treeWidget->setItemWidget(MapColorScheme,1,Map_Color_Scheme_Box);
    //Path
    QTreeWidgetItem *Path = new QTreeWidgetItem(QStringList()<<"Path");
    //设置图标
    Path->setIcon(0,QIcon(":/images/Path.png"));
    //checkbox
    QCheckBox *Path_Check = new QCheckBox();
    connect(Path_Check,&QCheckBox::stateChanged,this,&MainWindow::slot_display_path);
    //向treeWidget添加Path Top节点
    ui.treeWidget->addTopLevelItem(Path);
    //向Path添加checkbox
    ui.treeWidget->setItemWidget(Path,1,Path_Check);
    //Path topic
    QTreeWidgetItem *PathTopic = new QTreeWidgetItem(QStringList()<<"Topic");
    Path_Topic_Box = new QComboBox();
    Path_Topic_Box->addItem("/move_base/DWAPlannerROS/local_plan");
    Path_Topic_Box->setEditable(true);
    Path_Topic_Box->setMaximumWidth(150);
    Path->addChild(PathTopic);
    ui.treeWidget->setItemWidget(PathTopic,1,Path_Topic_Box);
    //Path color scheme
    QTreeWidgetItem *PathColorSheme = new QTreeWidgetItem(QStringList()<<"color");
    Path_Color_Box = new QComboBox();
    Path_Color_Box->addItem("0:12:255");
    Path_Color_Box->setEditable(true);
    Path_Color_Box->setMaximumWidth(150);
    Path->addChild(PathColorSheme);
    ui.treeWidget->setItemWidget(PathColorSheme,1,Path_Color_Box);
    //Marker
    QTreeWidgetItem* Marker=new QTreeWidgetItem(QStringList()<<"Marker");
    //设置图标
    Marker->setIcon(0,QIcon("://images/Marker.png"));
    //checkbox
    QCheckBox* Marker_Check=new QCheckBox();
    Marker_Check->setChecked(true);
//    connect(Marker_Check,SIGNAL(stateChanged(int)),this,SLOT(slot_display_marker(int)));
    connect(Marker_Check,&QCheckBox::stateChanged,this,&MainWindow::slot_display_marker);
    //向Treewidget添加Marker Top节点
    ui.treeWidget->addTopLevelItem(Marker);
    //向Marker添加checkbox
    ui.treeWidget->setItemWidget(Marker,1,Marker_Check);
    //Marker topic
    QTreeWidgetItem* MarkerTopic=new QTreeWidgetItem(QStringList()<<"Marker Topic");
    Marker_Topic_box=new QComboBox();
    Marker_Topic_box->addItem("/marker");
    Marker_Topic_box->setEditable(true);
    Marker_Topic_box->setMaximumWidth(150);
    Marker->addChild(MarkerTopic);
    ui.treeWidget->setItemWidget(MarkerTopic,1,Marker_Topic_box);
    //机器人Navigate 相关UI
    //Golabal Map
    QTreeWidgetItem* GlobalMap=new QTreeWidgetItem(QStringList()<<"Global Map");
    GlobalMap->setIcon(0,QIcon("://images/default_package_icon.png"));
    QCheckBox* GlobalMap_Check=new QCheckBox();
    connect(GlobalMap_Check,SIGNAL(stateChanged(int)),this,SLOT(slot_display_global_map(int)));
    ui.treeWidget->addTopLevelItem(GlobalMap);
    ui.treeWidget->setItemWidget(GlobalMap,1,GlobalMap_Check);
    //Global CostMap
    QTreeWidgetItem* Global_CostMap=new QTreeWidgetItem(QStringList()<<"Costmap");
    //设置图标
    Global_CostMap->setIcon(0,QIcon("://images/classes/Map.png"));
    //Global Map添加子节点
    GlobalMap->addChild(Global_CostMap);
    //Map topic
    QTreeWidgetItem* Global_CostMap_Topic=new QTreeWidgetItem(QStringList()<<"Topic");
    Global_CostMap_Topic_box=new QComboBox();
    Global_CostMap_Topic_box->addItem("/move_base/global_costmap/costmap");
    Global_CostMap_Topic_box->setEditable(true);
    Global_CostMap_Topic_box->setMaximumWidth(150);
    Global_CostMap->addChild(Global_CostMap_Topic);
    ui.treeWidget->setItemWidget(Global_CostMap_Topic,1,Global_CostMap_Topic_box);
    //Map color scheme
    QTreeWidgetItem* GlobalMapColorScheme=new QTreeWidgetItem(QStringList()<<"Color Scheme");
    GlobalMapColorScheme_box=new QComboBox();
    GlobalMapColorScheme_box->addItem("costmap");
    GlobalMapColorScheme_box->addItem("map");
    GlobalMapColorScheme_box->addItem("raw");
    GlobalMapColorScheme_box->setMaximumWidth(150);
    Global_CostMap->addChild(GlobalMapColorScheme);
    ui.treeWidget->setItemWidget(GlobalMapColorScheme,1,GlobalMapColorScheme_box);
    //Global Planner
    QTreeWidgetItem* Global_Planner=new QTreeWidgetItem(QStringList()<<"Planner");
    //设置图标
    Global_Planner->setIcon(0,QIcon("://images/classes/Path.png"));
    //向TGlobal Map添加Path Top节点
    GlobalMap->addChild(Global_Planner);
    //Path topic
    QTreeWidgetItem* Global_Planner_Topic=new QTreeWidgetItem(QStringList()<<"Topic");
    Global_Planner_Topic_box=new QComboBox();
    Global_Planner_Topic_box->addItem("/move_base/DWAPlannerROS/global_plan");
    Global_Planner_Topic_box->setEditable(true);
    Global_Planner_Topic_box->setMaximumWidth(150);
    Global_Planner->addChild(Global_Planner_Topic);
    ui.treeWidget->setItemWidget(Global_Planner_Topic,1,Global_Planner_Topic_box);
    //Path color scheme
    QTreeWidgetItem* Global_Planner_Color_Scheme=new QTreeWidgetItem(QStringList()<<"Color");
    Global_Planner_Color_box=new QComboBox();
    Global_Planner_Color_box->addItem("255:0:0");
    Global_Planner_Color_box->setEditable(true);
    Global_Planner_Color_box->setMaximumWidth(150);
    Global_Planner->addChild(Global_Planner_Color_Scheme);
    ui.treeWidget->setItemWidget(Global_Planner_Color_Scheme,1,Global_Planner_Color_box);
    //Local Map
    QTreeWidgetItem* LocalMap=new QTreeWidgetItem(QStringList()<<"Local Map");
    LocalMap->setIcon(0,QIcon("://images/default_package_icon.png"));
    QCheckBox* LocalMap_Check=new QCheckBox();
    connect(LocalMap_Check,SIGNAL(stateChanged(int)),this,SLOT(slot_display_local_map(int)));
    ui.treeWidget->addTopLevelItem(LocalMap);
    ui.treeWidget->setItemWidget(LocalMap,1,LocalMap_Check);
    //Local CostMap
    QTreeWidgetItem* Local_CostMap=new QTreeWidgetItem(QStringList()<<"Costmap");
    //设置图标
    Local_CostMap->setIcon(0,QIcon("://images/classes/Map.png"));
    //Local Map添加子节点
    LocalMap->addChild(Local_CostMap);
    //Map topic
    QTreeWidgetItem* Local_CostMap_Topic=new QTreeWidgetItem(QStringList()<<"Topic");
    Local_CostMap_Topic_box=new QComboBox();
    Local_CostMap_Topic_box->addItem("/move_base/local_costmap/costmap");
    Local_CostMap_Topic_box->setEditable(true);
    Local_CostMap_Topic_box->setMaximumWidth(150);
    Local_CostMap->addChild(Local_CostMap_Topic);
    ui.treeWidget->setItemWidget(Local_CostMap_Topic,1,Local_CostMap_Topic_box);
    //Map color scheme
    QTreeWidgetItem* LocalMapColorScheme=new QTreeWidgetItem(QStringList()<<"Color Scheme");
    LocalMapColorScheme_box=new QComboBox();
    LocalMapColorScheme_box->addItem("costmap");
    LocalMapColorScheme_box->addItem("map");
    LocalMapColorScheme_box->addItem("raw");
    LocalMapColorScheme_box->setMaximumWidth(150);
    Local_CostMap->addChild(LocalMapColorScheme);
    ui.treeWidget->setItemWidget(LocalMapColorScheme,1,LocalMapColorScheme_box);
    //Local Planner
    QTreeWidgetItem* Local_Planner=new QTreeWidgetItem(QStringList()<<"Planner");
    //设置图标
    Local_Planner->setIcon(0,QIcon("://images/classes/Path.png"));
    //向TLocal Map添加Path Top节点
    LocalMap->addChild(Local_Planner);
    //Path topic
    QTreeWidgetItem* Local_Planner_Topic=new QTreeWidgetItem(QStringList()<<"Topic");
    Local_Planner_Topic_box=new QComboBox();
    Local_Planner_Topic_box->addItem("/move_base/DWAPlannerROS/local_plan");
    Local_Planner_Topic_box->setEditable(true);
    Local_Planner_Topic_box->setMaximumWidth(150);
    Local_Planner->addChild(Local_Planner_Topic);
    ui.treeWidget->setItemWidget(Local_Planner_Topic,1,Local_Planner_Topic_box);
    //Path color scheme
    QTreeWidgetItem* Local_Planner_Color_Scheme=new QTreeWidgetItem(QStringList()<<"Color");
    Local_Planner_Color_box=new QComboBox();
    Local_Planner_Color_box->addItem("0:12:255");
    Local_Planner_Color_box->setEditable(true);
    Local_Planner_Color_box->setMaximumWidth(150);
    Local_Planner->addChild(Local_Planner_Color_Scheme);
    ui.treeWidget->setItemWidget(Local_Planner_Color_Scheme,1,Local_Planner_Color_box);
}








void MainWindow::slot_robot_audio(QString text)
{
//    qDebug()<<text;
//    QString input = "请前进1米";
    QRegularExpression regex("(\\D+)(\\d+)(\\D+)");
    QRegularExpressionMatch match = regex.match(text);
//    if (match.hasMatch() && match.capturedTexts().size() == 4) {
    QString action = match.captured(1); // "请前进"
    QString distance = match.captured(2); // "1"
    QString unit = match.captured(3); // "米"
//    qDebug() << "Action:" << action;
//    qDebug() << "Distance:" << distance;
//    qDebug() << "Unit:" << unit;
//    } else {
//        qDebug() << "Invalid input";
//    }
    float speed = distance.toFloat();
    unsigned long x = speed;
//    qDebug()<<distance;
//    qDebug()<<speed;
    if(action == "请前进"){
        qnode.move_base('i',1,0);
        QThread::sleep(x);
        qnode.cmd_stop();
    }
    else if(action == "请后退"){
        qnode.move_base(',',1,0);
        QThread::sleep(x);
        qnode.cmd_stop();
    }
    else if(action == "请左移"){
        qnode.left_cmd_vel();
        QThread::sleep(1);
        qnode.cmd_stop();
        QThread::sleep(1);
        qnode.left_cmd_vel_1(1);
        QThread::sleep(x);
        qnode.cmd_stop();
    }
    else if(action == "请右移"){
        qnode.right_cmd_vel();
        QThread::sleep(1);
        qnode.cmd_stop();
        QThread::sleep(1);
        qnode.right_cmd_vel_1(1);
        QThread::sleep(x);
        qnode.cmd_stop();
    }

//    QString str = "请带我去A101";
    QString extracted;
    int index = text.indexOf('A');
//    if (index != -1) {
    extracted = text.mid(index); // 从'A'开始提取到末尾
//        qDebug() << extracted;
//    }
    if(extracted == "A101"){
        qnode.set_goal(single_nav_goals[0].x,single_nav_goals[0].y,single_nav_goals[0].z);
    }
    else if(extracted == "A102"){
        qnode.set_goal(single_nav_goals[1].x,single_nav_goals[1].y,single_nav_goals[1].z);
    }
    else if(extracted == "A103"){
        qnode.set_goal(single_nav_goals[2].x,single_nav_goals[2].y,single_nav_goals[2].z);
    }
    else if(extracted == "A104"){
        qnode.set_goal(single_nav_goals[3].x,single_nav_goals[3].y,single_nav_goals[3].z);
    }
    else if(extracted == "A105"){
        qnode.set_goal(single_nav_goals[4].x,single_nav_goals[4].y,single_nav_goals[4].z);
    }
    else if(extracted == "A106"){
        qnode.set_goal(single_nav_goals[5].x,single_nav_goals[5].y,single_nav_goals[5].z);
    }
    else if(extracted == "A107"){
        qnode.set_goal(single_nav_goals[6].x,single_nav_goals[6].y,single_nav_goals[6].z);
    }
    else if(extracted == "A108"){
        qnode.set_goal(single_nav_goals[7].x,single_nav_goals[7].y,single_nav_goals[7].z);
    }
    else if(extracted == "A109"){
        qnode.set_goal(single_nav_goals[8].x,single_nav_goals[8].y,single_nav_goals[8].z);
    }
    else if(extracted == "A110"){
        qnode.set_goal(single_nav_goals[9].x,single_nav_goals[9].y,single_nav_goals[9].z);
    }
    else if(extracted == "A111"){
        qnode.set_goal(single_nav_goals[10].x,single_nav_goals[10].y,single_nav_goals[10].z);
    }
    else if(extracted == "A112"){
        qnode.set_goal(single_nav_goals[11].x,single_nav_goals[11].y,single_nav_goals[11].z);
    }
    else if(extracted == "A113"){
        qnode.set_goal(single_nav_goals[12].x,single_nav_goals[12].y,single_nav_goals[12].z);
    }
    else if(extracted == "A114"){
        qnode.set_goal(single_nav_goals[13].x,single_nav_goals[13].y,single_nav_goals[13].z);
    }
}

void MainWindow::slot_update_power(float value)
{
    ui.label_power->setText(QString::number(value).mid(0,5)+"V");
    double n = (value-10.5)/(12.5-0.5);
    int val = n*100;
    ui.progressBar->setValue(val);
}

//编辑地图
void demo04_ros_qt::MainWindow::on_edit_map_btn_clicked()
{
  MyPaint *w = new MyPaint();
  w->setWindowIcon(QIcon("://png/images/icons_index.png"));
  w->setWindowTitle("MAP 编辑器");
  //获取父窗口的位置，设置子窗口的位置
  QPoint globalPos = this->mapToGlobal(QPoint(0, 0));
  w->move(globalPos.x()+250, globalPos.y()+250);
  w->show();
}
//MainWindow::mypaint = nullptr;
//void MainWindow::on_edit_map_btn_clicked()
//{
//    static MyPaint *mypaint = nullptr;
//    qDebug()<<"edit_map_btn be used!";
//    static MyPaint *mypaint = new MyPaint();
//    mypaint = nullptr;
//    mypaint = new MyPaint();
//    if (mypaint == nullptr) {
//        mypaint = new MyPaint();
//        mypaint->setWindowIcon(QIcon("://png/images/icons_index.png"));
//        mypaint->setWindowTitle("MAP 编辑器");
//        QPoint globalPos = this->mapToGlobal(QPoint(0, 0));
//        mypaint->move(globalPos.x() + 250, globalPos.y() + 250);
//        mypaint->show();
//    } else {
//        mypaint->close();
//        mypaint = nullptr;  // 设置为空指针，下次点击时重新创建窗口
//    }
//}
//void MainWindow::on_edit_map_btn_clicked()
//{
//    MyPaint *mypaint = new MyPaint();
//    mypaint = new MyPaint();
    //  w->setParent(ui.tab_manager->setCurrentIndex(8));
    //  ui.tab_manager->addWidget(w);
    //  ui.tab_manager->setCurrentIndex()
    //  bool isOpen = false;
//    if (!isOpen) {
//        // 窗体尚未被打开
//        isOpen = true;
//        // 进行其他相关操作
//    } else {
//        // 窗体已经被打开过了
//        mypaint->close(); // 关闭窗体
//    }
//    mypaint->setWindowIcon(QIcon("://png/images/icons_index.png"));
//    mypaint->setWindowTitle("MAP 编辑器");
    //获取父窗口的位置，设置子窗口的位置
//    QPoint globalPos = this->mapToGlobal(QPoint(0, 0));
//    mypaint->move(globalPos.x()+250, globalPos.y()+250);
//    qDebug()<<"edit_map_btn be used!";
//    mypaint->show();
//}

void MainWindow::on_checkBox_nav_next_flag_stateChanged(int arg1)
{
  ui.next_nav_points_btn->setEnabled(arg1);
}

void MainWindow::slot_update_points_nav_pos(double x,double y,double z)
{
  //qDebug() << "slot_update_points_nav_pos";

  static bool fristFlag = false;
  ui.label_poses_X->setText(QString::number(x));
  ui.label_poses_Y->setText(QString::number(y));
  ui.label_poses_Z->setText(QString::number(z));
//  ui.label_pose_w->setText(QString::number(w));

  MyPose tempPose;
  tempPose.x=x;
  tempPose.y=y;
  tempPose.z=z;
//  tempPose.w=w;

  //清空历史数据
  if(fristFlag==0)
  {
    points_nav_goals.resize(0);
    fristFlag = true;
  }
  points_nav_goals.push_back(tempPose);

  //将导航路径画出来
//  drawNavPath();
}

//launch points nav
void MainWindow::on_start_points_nav_btn_clicked()
{
  static bool once_flag = false;
  if(!once_flag)
  {
    //继续巡航
    ui.start_points_nav_btn->setText("继续巡航");
    //创建线程开始标志
    qnode.pub_points_nav_start_flag(true);

    //qDebug()<<"points_nav_goals.size()"<<points_nav_goals.size();

    std::vector<geometry_msgs::Pose> tempPoseList;
    for (unsigned long i=0;i<points_nav_goals.size();++i) {
      geometry_msgs::Pose tempPose;
      tempPose.position.x    = points_nav_goals[i].x;
      tempPose.position.y    = points_nav_goals[i].y;
      tempPose.orientation.z = points_nav_goals[i].z;
//      QString a = QString::number(i+1);
      ui.label_pos_X_1->setText(QString::number(points_nav_goals[0].x));
      ui.label_pos_Y_1->setText(QString::number(points_nav_goals[0].y));
      ui.label_pos_Z_1->setText(QString::number(points_nav_goals[0].z));

      ui.label_pos_X_2->setText(QString::number(points_nav_goals[1].x));
      ui.label_pos_Y_2->setText(QString::number(points_nav_goals[1].y));
      ui.label_pos_Z_2->setText(QString::number(points_nav_goals[1].z));

      ui.label_pos_X_3->setText(QString::number(points_nav_goals[2].x));
      ui.label_pos_Y_3->setText(QString::number(points_nav_goals[2].y));
      ui.label_pos_Z_3->setText(QString::number(points_nav_goals[2].z));

      ui.label_pos_X_4->setText(QString::number(points_nav_goals[3].x));
      ui.label_pos_Y_4->setText(QString::number(points_nav_goals[3].y));
      ui.label_pos_Z_4->setText(QString::number(points_nav_goals[3].z));

      ui.label_pos_X_5->setText(QString::number(points_nav_goals[4].x));
      ui.label_pos_Y_5->setText(QString::number(points_nav_goals[4].y));
      ui.label_pos_Z_5->setText(QString::number(points_nav_goals[4].z));

      ui.label_pos_X_6->setText(QString::number(points_nav_goals[5].x));
      ui.label_pos_Y_6->setText(QString::number(points_nav_goals[5].y));
      ui.label_pos_Z_6->setText(QString::number(points_nav_goals[5].z));

      ui.label_pos_X_7->setText(QString::number(points_nav_goals[6].x));
      ui.label_pos_Y_7->setText(QString::number(points_nav_goals[6].y));
      ui.label_pos_Z_7->setText(QString::number(points_nav_goals[6].z));

      ui.label_pos_X_8->setText(QString::number(points_nav_goals[7].x));
      ui.label_pos_Y_8->setText(QString::number(points_nav_goals[7].y));
      ui.label_pos_Z_8->setText(QString::number(points_nav_goals[7].z));

      ui.label_pos_X_9->setText(QString::number(points_nav_goals[8].x));
      ui.label_pos_Y_9->setText(QString::number(points_nav_goals[8].y));
      ui.label_pos_Z_9->setText(QString::number(points_nav_goals[8].z));

      ui.label_pos_X_10->setText(QString::number(points_nav_goals[9].x));
      ui.label_pos_Y_10->setText(QString::number(points_nav_goals[9].y));
      ui.label_pos_Z_10->setText(QString::number(points_nav_goals[9].z));

      ui.label_pos_X_11->setText(QString::number(points_nav_goals[10].x));
      ui.label_pos_Y_11->setText(QString::number(points_nav_goals[10].y));
      ui.label_pos_Z_11->setText(QString::number(points_nav_goals[10].z));

      ui.label_pos_X_12->setText(QString::number(points_nav_goals[11].x));
      ui.label_pos_Y_12->setText(QString::number(points_nav_goals[11].y));
      ui.label_pos_Z_12->setText(QString::number(points_nav_goals[11].z));

      ui.label_pos_X_13->setText(QString::number(points_nav_goals[12].x));
      ui.label_pos_Y_13->setText(QString::number(points_nav_goals[12].y));
      ui.label_pos_Z_13->setText(QString::number(points_nav_goals[12].z));

      ui.label_pos_X_14->setText(QString::number(points_nav_goals[13].x));
      ui.label_pos_Y_14->setText(QString::number(points_nav_goals[13].y));
      ui.label_pos_Z_14->setText(QString::number(points_nav_goals[13].z));

//      tempPose.orientation.w = points_nav_goals[i].w;
      tempPoseList.push_back(tempPose);
    }

    qnode.get_points_nav_info(tempPoseList,
                              ui.lineEdit_points_nav_num->text().toInt(),
                              ui.lineEdit_points_nav_stop_time->text().toInt(),
                              ui.checkBox_nav_next_flag->isChecked());
    //qDebug()<<ui.checkBox_nav_next_flag->isChecked();

    once_flag = true;
  }
  else
  {
    //继续巡航任务
    qnode.set_stop_points_nav(false);
  }

//  img_nav_state_2->load("://images/robot2.png");
//  ui.label_nav_state_2->setPixmap(QPixmap::fromImage(*img_nav_state_2));
}

//stop nav 暂停当前巡航任务
void MainWindow::on_stop_nav_points_btn_clicked()
{
  //暂停当前巡航任务
  qnode.set_stop_points_nav(true);
//  img_nav_state_2->load("://images/error.png");
//  ui.label_nav_state_2->setPixmap(QPixmap::fromImage(*img_nav_state_2));
}

//next flag on nav
void MainWindow::on_next_nav_points_btn_clicked()
{
  qnode.set_points_nav_next_btn_click();

//  img_nav_state_2->load("://images/Navigate.png");
//  ui.label_nav_state_2->setPixmap(QPixmap::fromImage(*img_nav_state_2));
}

//back nav
//void MainWindow::on_back_nav_points_btn_clicked()
//{
  //qDebug() << "on_back_nav_points_btn_clicked";
//  qnode.set_goal(back_pose.x,back_pose.y,back_pose.z,back_pose.w);
//  img_nav_state_2->load("://images/return.png");
//  ui.label_nav_state_2->setPixmap(QPixmap::fromImage(*img_nav_state_2));
//}

void MainWindow::slot_on_onepoint_nav_btn_clicked()
{
    bool switchFlag = false;

    if(ui.rad_A101->isChecked() || ui.rad_A102->isChecked() || ui.rad_A103->isChecked() ||
       ui.rad_A104->isChecked() || ui.rad_A105->isChecked() || ui.rad_A106->isChecked() ||
       ui.rad_A107->isChecked() || ui.rad_A108->isChecked() || ui.rad_A109->isChecked() ||
       ui.rad_A110->isChecked() || ui.rad_A111->isChecked() || ui.rad_A112->isChecked() ||
       ui.rad_A113->isChecked() || ui.rad_A114->isChecked()){
      switchFlag = true;
    }

    if(!switchFlag)
    {
      QMessageBox msgBox;
      msgBox.setWindowTitle("单点选择警告");
      msgBox.setText("请先设置单点选择!    ");
      msgBox.exec();
//        qnode.log(Info,"单点选择警告");
//        qnode.log(Info,"请先设置单点选择!");
    }
    else
    {
      myrviz_2->Set_single_nav_Pose();
    }
}

void MainWindow::slot_update_onepoint_nav_pos(double x,double y,double z)
{
//    ui.pos_x->setText(QString::number(x));
//    ui.pos_y->setText(QString::number(y));
//    ui.pos_z->setText(QString::number(z));
//    ui.label_pose_w->setText(QString::number(w));
    ui.label_pose_X->setText(QString::number(x));
    ui.label_pose_Y->setText(QString::number(y));
    ui.label_pose_Z->setText(QString::number(z));

    unsigned long switch_num = 0;

    if(     ui.rad_A101->isChecked()) switch_num = 0;
    else if(ui.rad_A102->isChecked()) switch_num = 1;
    else if(ui.rad_A103->isChecked()) switch_num = 2;
    else if(ui.rad_A104->isChecked()) switch_num = 3;
    else if(ui.rad_A105->isChecked()) switch_num = 4;
    else if(ui.rad_A106->isChecked()) switch_num = 5;
    else if(ui.rad_A107->isChecked()) switch_num = 6;
    else if(ui.rad_A108->isChecked()) switch_num = 7;
    else if(ui.rad_A109->isChecked()) switch_num = 8;
    else if(ui.rad_A110->isChecked()) switch_num = 9;
    else if(ui.rad_A111->isChecked()) switch_num = 10;
    else if(ui.rad_A112->isChecked()) switch_num = 11;
    else if(ui.rad_A113->isChecked()) switch_num = 12;
    else if(ui.rad_A114->isChecked()) switch_num = 13;

    single_nav_goals[switch_num].x=x;
    single_nav_goals[switch_num].y=y;
    single_nav_goals[switch_num].z=z;
//    single_nav_goals[switch_num].w=w;

//    int A101_X = single_nav_goals[0].x;
    ui.A101_pos_X->setText(QString::number(single_nav_goals[0].x));
    ui.A101_pos_Y->setText(QString::number(single_nav_goals[0].y));
    ui.A101_pos_Z->setText(QString::number(single_nav_goals[0].z));

    ui.A102_pos_X->setText(QString::number(single_nav_goals[1].x));
    ui.A102_pos_Y->setText(QString::number(single_nav_goals[1].y));
    ui.A102_pos_Z->setText(QString::number(single_nav_goals[1].z));

    ui.A103_pos_X->setText(QString::number(single_nav_goals[2].x));
    ui.A103_pos_Y->setText(QString::number(single_nav_goals[2].y));
    ui.A103_pos_Z->setText(QString::number(single_nav_goals[2].z));

    ui.A104_pos_X->setText(QString::number(single_nav_goals[3].x));
    ui.A104_pos_Y->setText(QString::number(single_nav_goals[3].y));
    ui.A104_pos_Z->setText(QString::number(single_nav_goals[3].z));

    ui.A105_pos_X->setText(QString::number(single_nav_goals[4].x));
    ui.A105_pos_Y->setText(QString::number(single_nav_goals[4].y));
    ui.A105_pos_Z->setText(QString::number(single_nav_goals[4].z));

    ui.A106_pos_X->setText(QString::number(single_nav_goals[5].x));
    ui.A106_pos_Y->setText(QString::number(single_nav_goals[5].y));
    ui.A106_pos_Z->setText(QString::number(single_nav_goals[5].z));

    ui.A107_pos_X->setText(QString::number(single_nav_goals[6].x));
    ui.A107_pos_Y->setText(QString::number(single_nav_goals[6].y));
    ui.A107_pos_Z->setText(QString::number(single_nav_goals[6].z));

    ui.A108_pos_X->setText(QString::number(single_nav_goals[7].x));
    ui.A108_pos_Y->setText(QString::number(single_nav_goals[7].y));
    ui.A108_pos_Z->setText(QString::number(single_nav_goals[7].z));

    ui.A109_pos_X->setText(QString::number(single_nav_goals[8].x));
    ui.A109_pos_Y->setText(QString::number(single_nav_goals[8].y));
    ui.A109_pos_Z->setText(QString::number(single_nav_goals[8].z));

    ui.A110_pos_X->setText(QString::number(single_nav_goals[9].x));
    ui.A110_pos_Y->setText(QString::number(single_nav_goals[9].y));
    ui.A110_pos_Z->setText(QString::number(single_nav_goals[9].z));

    ui.A111_pos_X->setText(QString::number(single_nav_goals[10].x));
    ui.A111_pos_Y->setText(QString::number(single_nav_goals[10].y));
    ui.A111_pos_Z->setText(QString::number(single_nav_goals[10].z));

    ui.A112_pos_X->setText(QString::number(single_nav_goals[11].x));
    ui.A112_pos_Y->setText(QString::number(single_nav_goals[11].y));
    ui.A112_pos_Z->setText(QString::number(single_nav_goals[11].z));

    ui.A113_pos_X->setText(QString::number(single_nav_goals[12].x));
    ui.A113_pos_Y->setText(QString::number(single_nav_goals[12].y));
    ui.A113_pos_Z->setText(QString::number(single_nav_goals[12].z));

    ui.A114_pos_X->setText(QString::number(single_nav_goals[13].x));
    ui.A114_pos_Y->setText(QString::number(single_nav_goals[13].y));
    ui.A114_pos_Z->setText(QString::number(single_nav_goals[13].z));
}

void MainWindow::slot_set_return_pose()
{
    ui.return_x->setText(ui.pos_x->text());
    ui.return_y->setText(ui.pos_y->text());
    ui.return_z->setText(ui.pos_z->text());
}

void MainWindow::slot_return_pose()
{
    qnode.set_goal(ui.return_x->text().toDouble(),ui.return_y->text().toDouble(),ui.return_z->text().toDouble());
}

void MainWindow::slot_update_pose(double x,double y,double z)
{
    ui.pos_x->setText(QString::number(x));
    ui.pos_y->setText(QString::number(y));
    ui.pos_z->setText(QString::number(z));
}

void MainWindow::slot_display_global_map(int state)
{
    bool enable = state>1?true:false;
    QStringList qli = Global_Planner_Color_box->currentText().split(":");
    QColor color = QColor(qli[0].toInt(),qli[1].toInt(),qli[2].toInt());
    myrviz->Display_Global_Map(Global_CostMap_Topic_box->currentText(),GlobalMapColorScheme_box->currentText(),Global_Planner_Topic_box->currentText(),color,enable);
    myrviz_2->Display_Global_Map(Global_CostMap_Topic_box->currentText(),GlobalMapColorScheme_box->currentText(),Global_Planner_Topic_box->currentText(),color,enable);
    myrviz_3->Display_Global_Map(Global_CostMap_Topic_box->currentText(),GlobalMapColorScheme_box->currentText(),Global_Planner_Topic_box->currentText(),color,enable);
}

void MainWindow::slot_display_local_map(int state)
{
    bool enable = state>1?true:false;
    QStringList qli = Local_Planner_Color_box->currentText().split(":");
    QColor color = QColor(qli[0].toInt(),qli[1].toInt(),qli[2].toInt());
    myrviz->Display_Local_Map(Local_CostMap_Topic_box->currentText(),LocalMapColorScheme_box->currentText(),Local_Planner_Topic_box->currentText(),color,enable);
    myrviz_2->Display_Local_Map(Local_CostMap_Topic_box->currentText(),LocalMapColorScheme_box->currentText(),Local_Planner_Topic_box->currentText(),color,enable);
    myrviz_3->Display_Local_Map(Local_CostMap_Topic_box->currentText(),LocalMapColorScheme_box->currentText(),Local_Planner_Topic_box->currentText(),color,enable);
}

void MainWindow::slot_set_start_pose()
{
    myrviz->Set_Start_pose();
    myrviz_2->Set_Start_pose();
    myrviz_3->Set_Start_pose();
}

void MainWindow::slot_set_goal_pose()
{
    myrviz->Set_Goal_pose();
    myrviz_2->Set_Goal_pose();
    myrviz_3->Set_Goal_pose();
}

void MainWindow::slot_display_marker(int state)
{
    bool enable=state>1?true:false;
    myrviz->Display_Marker(Marker_Topic_box->currentText(),enable);
    myrviz_2->Display_Marker(Marker_Topic_box->currentText(),enable);
    myrviz_3->Display_Marker(Marker_Topic_box->currentText(),enable);
}

void MainWindow::slot_display_path(int state)
{
    bool enable = state>1?true:false;
    QStringList qli = Path_Color_Box->currentText().split(":");
    QColor color = QColor(qli[0].toInt(),qli[1].toInt(),qli[2].toInt());
    myrviz->Display_Path(Path_Color_Box->currentText(),color,enable);
    myrviz_2->Display_Path(Path_Color_Box->currentText(),color,enable);
    myrviz_3->Display_Path(Path_Color_Box->currentText(),color,enable);
}

void MainWindow::slot_display_map(int state)
{
    bool enable = state>1?true:false;
    myrviz->Display_Map(Map_Topic_Box->currentText(),Map_Color_Scheme_Box->currentText(),enable);
    myrviz_2->Display_Map(Map_Topic_Box->currentText(),Map_Color_Scheme_Box->currentText(),enable);
    myrviz_3->Display_Map(Map_Topic_Box->currentText(),Map_Color_Scheme_Box->currentText(),enable);
}

void MainWindow::slot_display_robotmodel(int state)
{
    bool enable = state>1?true:false;
    myrviz->Display_RobotModel(enable);
    myrviz_2->Display_RobotModel(enable);
    myrviz_3->Display_RobotModel(enable);
}

void MainWindow::slot_display_laserscan(int state)
{
    bool enable = state>1?true:false;
    myrviz->Display_LaserScan(Laser_Topic_Box->currentText(),enable);
    myrviz_2->Display_LaserScan(Laser_Topic_Box->currentText(),enable);
    myrviz_3->Display_LaserScan(Laser_Topic_Box->currentText(),enable);
}

void MainWindow::slot_display_tf(int state)
{
    bool enable = state>1?true:false;
    myrviz->Display_TF(enable);
    myrviz_2->Display_TF(enable);
    myrviz_3->Display_TF(enable);
}

void MainWindow::slot_display_grid(int state)
{
    bool enable = state>1?true:false;
    QStringList qli = Grid_Color_Box->currentText().split(":");
    QColor color = QColor(qli[0].toInt(),qli[1].toInt(),qli[2].toInt());
    myrviz->Display_Grid(Cell_Count_Box->text().toInt(),color,enable);
    myrviz_2->Display_Grid(Cell_Count_Box->text().toInt(),color,enable);
    myrviz_3->Display_Grid(Cell_Count_Box->text().toInt(),color,enable);
}

void MainWindow::slot_treewidget_value_change(QString)
{
    myrviz->Set_FixedFrame(fix_box->currentText());
    myrviz_2->Set_FixedFrame(fix_box->currentText());
    myrviz_3->Set_FixedFrame(fix_box->currentText());
}

void MainWindow::slot_open_process_gazebo()
{
//    QString launchCommand_gazebo = "roslaunch urdf02_gazebo demo03_env.launch";
//    process_gazebo = new QProcess;
//    process_gazebo->setParent(this);
//    process_gazebo->start(launchCommand_gazebo);
      QString program = "/usr/bin/gnome-terminal"; // 终端程序的路径
      QStringList arguments;
      arguments << "-e" << "/bin/bash -c 'roslaunch urdf02_gazebo demo03_env.launch; exec /bin/bash'"; // 要在终端中执行的命令
      QProcess::startDetached(program, arguments);
}

void MainWindow::slot_open_process_navigation()
{
//    QString launchCommand_navigation = "roslaunch nav_demo nav05_move_base.launch";
//    process_navigation = new QProcess;
//    process_navigation->setParent(this);
//    process_navigation->start(launchCommand_navigation);
    QString program = "/usr/bin/gnome-terminal"; // 终端程序的路径
    QStringList arguments;
    arguments << "-e" << "/bin/bash -c 'roslaunch nav_demo nav05_move_base.launch; exec /bin/bash'"; // 要在终端中执行的命令
    QProcess::startDetached(program, arguments);
}

void MainWindow::slot_close_process_gazebo()
{
//    process_gazebo->kill();
}

void MainWindow::slot_close_process_navigation()
{
//    process_navigation->kill();
}

void MainWindow::slot_sub_image()
{
    qnode.sub_image(ui.lineEdit_image->text());
}

void MainWindow::slot_update_image(QImage im)
{
    ui.label_image->setPixmap(QPixmap::fromImage(im));
}

void MainWindow::slot_cmd_stop()
{
    qnode.cmd_stop();
}

void MainWindow::slot_update_dashboard(float x,float y)
{
    ui.label_dir_x->setText(x>0?"正向":"反向");
    ui.label_dir_y->setText(y>0?"正向":"反向");
//    speed_x_dashboard->setValue(abs(x)*100);
//    speed_y_dashboard->setValue(abs(y)*100);
    speed_x_dashboard->set_speed(abs(x)*100);
    speed_y_dashboard->set_speed(abs(y)*100);
    float liner = abs(x)*100;
    float turn = abs(y)*100;

    if(liner>=0 && liner<=0.2){
        speed_x_dashboard->set_gear(DashBoard::kGear_1);
    }
    else if(liner>0.2 && liner<=0.4){
        speed_x_dashboard->set_gear(DashBoard::kGear_2);
    }
    else if(liner>0.4 && liner<=0.6){
        speed_x_dashboard->set_gear(DashBoard::kGear_3);
    }
    else if(liner>0.6 && liner<=0.8){
        speed_x_dashboard->set_gear(DashBoard::kGear_4);
    }
    else if(liner>0.8 && liner<=1){
        speed_x_dashboard->set_gear(DashBoard::kGear_5);
    }

    if(turn>=0 && turn<=0.2){
        speed_y_dashboard->set_gear(DashBoard::kGear_1);
    }
    else if(turn>0.2 && turn<=0.4){
        speed_y_dashboard->set_gear(DashBoard::kGear_2);
    }
    else if(turn>0.4 && turn<=0.6){
        speed_y_dashboard->set_gear(DashBoard::kGear_3);
    }
    else if(turn>0.6 && turn<=0.8){
        speed_y_dashboard->set_gear(DashBoard::kGear_4);
    }
    else if(turn>0.8 && turn<=1){
        speed_y_dashboard->set_gear(DashBoard::kGear_5);
    }
}

void MainWindow::slot_horizonSlider_lineEdit_linear(int value)
{
    ui.lineEdit_linear->setText(QString::number(value));
}

void MainWindow::slot_horizonSlider_lineEdit_raw(int value)
{
    ui.lineEdit_raw->setText(QString::number(value));
}

void MainWindow::slot_lineEdit_horizonSlider_linear(QString str)
{
    ui.horizontalSlider_linear->setValue(str.toInt());
}

void MainWindow::slot_lineEdit_horizonSlider_raw(QString str)
{
    ui.horizontalSlider_raw->setValue(str.toInt());
}

void MainWindow::initTopicList()
{
    ui.topic_listWidget->clear();
    ui.topic_listWidget->addItem(QString("%1   (%2)").arg("Name","Type"));
    QMap<QString,QString> topic_list= qnode.get_topic_list();
    for(QMap<QString,QString>::iterator iter=topic_list.begin();iter!=topic_list.end();iter++)
    {
       ui.topic_listWidget->addItem(QString("%1   (%2)").arg(iter.key(),iter.value()));
//       ui.topic_listWidget->addItem("hello");
    }
}

void MainWindow::slot_refresh_topic()
{
    initTopicList();
//    ui.topic_listWidget->clear();
//    ui.topic_listWidget->addItem(QString("%1   (%2)").arg("Name","Type"));
//    QMap<QString,QString> topic_list= qnode.get_topic_list();
//    for(QMap<QString,QString>::iterator iter=topic_list.begin();iter!=topic_list.end();iter++)
//    {
//       ui.topic_listWidget->addItem(QString("%1   (%2)").arg(iter.key(),iter.value()));
//       ui.topic_listWidget->addItem("hello");
//    }
}

//速度控制相关按钮处理槽函数
void MainWindow::slot_cmd_control()
{

    QPushButton* btn=qobject_cast<QPushButton*>(sender());
    char key=btn->text().toStdString()[0];
    //速度
    float liner=ui.horizontalSlider_linear->value()*0.01;
    float turn=ui.horizontalSlider_raw->value()*0.01;
    bool is_all=ui.checkBox_k->isChecked();
    switch (key) {
        case 'u':
            qnode.move_base(is_all?'U':'u',liner,turn);
        break;
        case 'i':
            qnode.move_base(is_all?'I':'i',liner,turn);
        break;
        case 'o':
            qnode.move_base(is_all?'O':'o',liner,turn);
        break;
        case 'j':
            qnode.move_base(is_all?'J':'j',liner,turn);
        break;
        case 'l':
            qnode.move_base(is_all?'L':'l',liner,turn);
        break;
        case 'm':
            qnode.move_base(is_all?'M':'m',liner,turn);
        break;
        case ',':
            qnode.move_base(is_all?'<':',',liner,turn);
        break;
        case '.':
            qnode.move_base(is_all?'>':'.',liner,turn);
        break;
    }
}

void MainWindow::slot_rockKeyChange(int key) {
  //速度
  float liner = ui.horizontalSlider_linear->value() * 0.01;
  float turn = ui.horizontalSlider_raw->value() * 0.01;
  bool is_all = ui.checkBox_k->isChecked();
  switch (key) {
    case upleft:
      qnode.move_base(is_all ? 'U' : 'u', liner, turn);
      break;
    case up:
      qnode.move_base(is_all ? 'I' : 'i', liner, turn);
      break;
    case upright:
      qnode.move_base(is_all ? 'O' : 'o', liner, turn);
      break;
    case left:
      qnode.move_base(is_all ? 'J' : 'j', liner, turn);
      break;
    case right:
      qnode.move_base(is_all ? 'L' : 'l', liner, turn);
      break;
    case down:
      qnode.move_base(is_all ? 'M' : 'm', liner, turn);
      break;
    case downleft:
      qnode.move_base(is_all ? '<' : ',', liner, turn);
      break;
    case downright:
      qnode.move_base(is_all ? '>' : '.', liner, turn);
      break;
  }
}

MainWindow::~MainWindow() {}

/*****************************************************************************
** Implementation [Slots]
*****************************************************************************/

void MainWindow::showNoMasterMessage() {
	QMessageBox msgBox;
	msgBox.setText("Couldn't find the ros master.");
	msgBox.exec();
    close();
}

/*
 * These triggers whenever the button is clicked, regardless of whether it
 * is already checked or not.
 */

void MainWindow::on_button_connect_clicked(bool check ) {
	if ( ui.checkbox_use_environment->isChecked() ) {
		if ( !qnode.init() ) {
            showNoMasterMessage();
            //未连接rosMaster，默认为rviz不可用
            ui.treeWidget->setEnabled(false);
		} else {
			ui.button_connect->setEnabled(false);
            //连接rosMaster，认为rviz可用
            ui.treeWidget->setEnabled(true);
            //初始化myrviz
            myrviz = new qrviz(ui.verticalLayout_rviz);
            myrviz_2 = new qrviz(ui.verticalLayout_rviz_2);
            myrviz_3 = new qrviz(ui.verticalLayout_rviz_3);
		}
	} else {
		if ( ! qnode.init(ui.line_edit_master->text().toStdString(),
				   ui.line_edit_host->text().toStdString()) ) {
			showNoMasterMessage();
            //未连接rosMaster，默认为rviz不可用
            ui.treeWidget->setEnabled(false);
		} else {
			ui.button_connect->setEnabled(false);
			ui.line_edit_master->setReadOnly(true);
			ui.line_edit_host->setReadOnly(true);
			ui.line_edit_topic->setReadOnly(true);
            //连接rosMaster，认为rviz可用
            ui.treeWidget->setEnabled(true);
            //初始化myrviz
            myrviz = new qrviz(ui.verticalLayout_rviz);
            myrviz_2 = new qrviz(ui.verticalLayout_rviz_2);
            myrviz_3 = new qrviz(ui.verticalLayout_rviz_3);
		}
	}
}


void MainWindow::on_checkbox_use_environment_stateChanged(int state) {
	bool enabled;
	if ( state == 0 ) {
		enabled = true;
	} else {
		enabled = false;
	}
	ui.line_edit_master->setEnabled(enabled);
	ui.line_edit_host->setEnabled(enabled);
	//ui.line_edit_topic->setEnabled(enabled);
}

/*****************************************************************************
** Implemenation [Slots][manually connected]
*****************************************************************************/

/**
 * This function is signalled by the underlying model. When the model changes,
 * this will drop the cursor down to the last line in the QListview to ensure
 * the user can always see the latest log message.
 */
void MainWindow::updateLoggingView() {
        ui.view_logging->scrollToBottom();
}

/*****************************************************************************
** Implementation [Menu]
*****************************************************************************/

void MainWindow::on_actionAbout_triggered() {
    QMessageBox::about(this, tr("About ..."),tr("<h2>PACKAGE_NAME Test Program 0.10</h2><p>Copyright Yujin Robot</p><p>This package needs an about description.</p>"));
}

/*****************************************************************************
** Implementation [Configuration]
*****************************************************************************/

void MainWindow::ReadSettings() {
    QSettings settings("Qt-Ros Package", "demo04_ros_qt");
    restoreGeometry(settings.value("geometry").toByteArray());
    restoreState(settings.value("windowState").toByteArray());
    QString master_url = settings.value("master_url",QString("http://127.0.0.1:11311/")).toString();
    QString host_url = settings.value("host_url", QString("127.0.0.1")).toString();
    //QString topic_name = settings.value("topic_name", QString("/chatter")).toString();
    ui.line_edit_master->setText(master_url);
    ui.line_edit_host->setText(host_url);
    //ui.line_edit_topic->setText(topic_name);
    bool remember = settings.value("remember_settings", false).toBool();
    ui.checkbox_remember_settings->setChecked(remember);
    bool checked = settings.value("use_environment_variables", false).toBool();
    ui.checkbox_use_environment->setChecked(checked);
    if ( checked ) {
    	ui.line_edit_master->setEnabled(false);
    	ui.line_edit_host->setEnabled(false);
    	//ui.line_edit_topic->setEnabled(false);
    }
}

void MainWindow::WriteSettings() {
    QSettings settings("Qt-Ros Package","demo04_ros_qt");
    settings.setValue("master_url",ui.line_edit_master->text());
    settings.setValue("host_url",ui.line_edit_host->text());
    //settings.setValue("topic_name",ui.line_edit_topic->text());
    settings.setValue("use_environment_variables",QVariant(ui.checkbox_use_environment->isChecked()));
    settings.setValue("geometry",saveGeometry());
    settings.setValue("windowState",saveState());
    settings.setValue("remember_settings",QVariant(ui.checkbox_remember_settings->isChecked()));

}

void MainWindow::closeEvent(QCloseEvent *event)
{
	WriteSettings();
	QMainWindow::closeEvent(event);
}

}  // namespace demo04_ros_qt

