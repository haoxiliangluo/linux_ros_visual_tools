#include "../include/demo04_ros_qt/qrviz.hpp"

qrviz::qrviz(QVBoxLayout *layout)
{
    //创建rviz panel
    render_panel_ = new rviz::RenderPanel();
    //向layout添加render_panel_
    layout->addWidget(render_panel_);
    //创建rviz控制对象
    manger_ = new rviz::VisualizationManager(render_panel_);
    tool_manager_ = manger_->getToolManager();
    ROS_ASSERT(manger_!=nullptr);
    //初始化render_panel_
    render_panel_->initialize(manger_->getSceneManager(),manger_);
    manger_->setFixedFrame("map");
    //初始化rviz控制对象
    manger_->initialize();
    manger_->startUpdate();
    manger_->removeAllDisplays();

}

void qrviz::Set_FixedFrame(QString Frame_name)
{
    manger_->setFixedFrame(Frame_name);
//    qDebug()<<manger_->getFixedFrame();
}

void qrviz::Display_Grid(int Cell_Count, QColor color, bool enable)
{
    if(Grid_!=nullptr){
        delete Grid_;
        Grid_=nullptr;
    }
    Grid_ = manger_->createDisplay("rviz/Grid","myGrid",enable);
    //设置Cell_Count
    Grid_->subProp("Plane Cell Count")->setValue(Cell_Count);
    //设置颜色
    Grid_->subProp("Color")->setValue(color);
    ROS_ASSERT(Grid_!=nullptr);
}

void qrviz::Display_TF(bool enable)
{
    if(TF_!=nullptr){
        delete TF_;
        TF_=nullptr;
    }
    TF_ = manger_->createDisplay("rviz/TF","myTF",enable);
    ROS_ASSERT(TF_!=nullptr);
}

void qrviz::Display_LaserScan(QString laser_topic, bool enable)
{
    if(LaserScan_!=nullptr){
        delete LaserScan_;
        LaserScan_=nullptr;
    }
    LaserScan_ = manger_->createDisplay("rviz/LaserScan","myLaserScan",enable);
    LaserScan_->subProp("Topic")->setValue(laser_topic);
    ROS_ASSERT(LaserScan_!=nullptr);
}

void qrviz::Display_RobotModel(bool enable)
{
    if(RobotModel_!=nullptr){
        delete RobotModel_;
        RobotModel_=nullptr;
    }
    RobotModel_ = manger_->createDisplay("rviz/RobotModel","myRobotModel",enable);
    ROS_ASSERT(RobotModel_!=nullptr);
}

void qrviz::Display_Map(QString topic, QString color_scheme, bool enable)
{
    if(Map_!=nullptr){
        delete Map_;
        Map_=nullptr;
    }
    Map_ = manger_->createDisplay("rviz/Map","myMap",enable);
    Map_->subProp("Topic")->setValue(topic);
    Map_->subProp("Color Scheme")->setValue(color_scheme);
    ROS_ASSERT(Map_!=nullptr);
}

void qrviz::Display_Path(QString topic, QColor color, bool enable)
{
    if(Path_!=nullptr){
        delete Path_;
        Path_=nullptr;
    }
    Path_ = manger_->createDisplay("rviz/Path","myPath",enable);
    Path_->subProp("Topic")->setValue(topic);
    Map_->subProp("Color")->setValue(color);
    ROS_ASSERT(Path_!=nullptr);
}

void qrviz::Display_Marker(QString marker_topic,bool enable)
{
    if(Marker_!=NULL)
    {
        delete Marker_;
        Marker_=NULL;
    }
    Marker_=manger_->createDisplay("rviz/Marker","myMarker",enable);
    ROS_ASSERT(Marker_!=NULL);
    Marker_->subProp("Marker Topic")->setValue(marker_topic);
//    qDebug()<< "test Display_Marker";
}

void qrviz::Set_Start_pose()
{
    rviz::Tool *current_tool_ = tool_manager_->addTool("rviz/SetInitialPose");
    //设置当前使用的工具
    tool_manager_->setCurrentTool(current_tool_);
}

void qrviz::Set_Goal_pose()
{
    rviz::Tool *current_tool_ = tool_manager_->addTool("rviz/SetGoal");
    //获取属性容器
    rviz::Property *pro = current_tool_->getPropertyContainer();
    //设置发布导航目标点的topic
    pro->subProp("Topic")->setValue("/move_base_simple/goal");
    //设置当前使用的工具
    tool_manager_->setCurrentTool(current_tool_);
}

void qrviz::Display_Global_Map(QString CostMap_Topic, QString CostMap_Color, QString Path_Topic, QColor Path_Color, bool enable)
{
    if(Global_Map_!=nullptr){
        delete Global_Map_;
        Global_Map_ = nullptr;
    }
    if(Global_Path_!=nullptr){
        delete Global_Path_;
        Global_Path_ = nullptr;
    }
    Global_Map_ = manger_->createDisplay("rviz/Map","GlobalMap",enable);
    ROS_ASSERT(Global_Map_!=nullptr);
    Global_Path_ = manger_->createDisplay("rviz/Path","GlobalPlanner",enable);
    ROS_ASSERT(Global_Path_!=nullptr);
    Global_Map_->subProp("Topic")->setValue(CostMap_Topic);
    Global_Map_->subProp("Color Scheme")->setValue(CostMap_Color);
    Global_Map_->subProp("Topic")->setValue(Path_Topic);
    Global_Map_->subProp("Color")->setValue(Path_Color);
}

void qrviz::Display_Local_Map(QString CostMap_Topic, QString CostMap_Color, QString Path_Topic, QColor Path_Color, bool enable)
{
    if(Local_Map_!=nullptr){
        delete Local_Map_;
        Local_Map_ = nullptr;
    }
    if(Local_Path_!=nullptr){
        delete Local_Path_;
        Local_Path_ = nullptr;
    }
    Local_Map_ = manger_->createDisplay("rviz/Map","LocalMap",enable);
    ROS_ASSERT(Local_Map_!=nullptr);
    Local_Path_ = manger_->createDisplay("rviz/Path","LocalPlanner",enable);
    ROS_ASSERT(Local_Path_!=nullptr);
    Local_Map_->subProp("Topic")->setValue(CostMap_Topic);
    Local_Map_->subProp("Color Scheme")->setValue(CostMap_Color);
    Local_Map_->subProp("Topic")->setValue(Path_Topic);
    Local_Map_->subProp("Color")->setValue(Path_Color);
}




void qrviz::Set_single_nav_Pose()
{
     rviz::Tool* current_tool_=tool_manager_->addTool("rviz/SetGoal");
     current_tool_->setCursor(Qt::ArrowCursor);
     //获取属性容器
     rviz::Property* pro=current_tool_->getPropertyContainer();
     //
     pro->subProp("Topic")->setValue("/single_goal");
     //设置当前使用的工具
     tool_manager_->setCurrentTool(current_tool_);
}

void qrviz::Set_points_nav_Pose()
{
    rviz::Tool* current_tool_=tool_manager_->addTool("rviz/SetGoal");
    current_tool_->setCursor(Qt::ArrowCursor);
    //获取属性容器
    rviz::Property* pro=current_tool_->getPropertyContainer();
    //
    pro->subProp("Topic")->setValue("/points_goal");
    //设置当前使用的工具
    tool_manager_->setCurrentTool(current_tool_);
}
