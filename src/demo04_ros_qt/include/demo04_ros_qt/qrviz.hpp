#ifndef QRVIZ_HPP
#define QRVIZ_HPP

#include <QObject>
#include <ros/ros.h>
#include <rviz/visualization_manager.h>
#include <rviz/render_panel.h>
#include <rviz/display.h>
#include <rviz/tool_manager.h>
#include <rviz/tool.h>
#include <QVBoxLayout>
#include <QDebug>

class qrviz
{
public:
    qrviz(QVBoxLayout *layout);
    void Set_FixedFrame(QString Frame_name);
    void Display_Grid(int Cell_Count,QColor color,bool enable);
    void Display_TF(bool enable);
    void Display_LaserScan(QString laser_topic,bool enable);
    void Display_RobotModel(bool enable);
    void Display_Map(QString topic,QString color_scheme,bool enable);
    void Display_Path(QString topic,QColor color,bool enable);
    void Display_Marker(QString marker_topic,bool enable);
    void Set_Start_pose();
    void Set_Goal_pose();
    void Display_Global_Map(QString CostMap_Topic,QString CostMap_Color,QString Path_Topic,QColor Path_Color,bool enable);
    void Display_Local_Map(QString CostMap_Topic,QString CostMap_Color,QString Path_Topic,QColor Path_Color,bool enable);
    //A101-A114的导航点设置
    void Set_single_nav_Pose();
    //多点巡航设置
    void Set_points_nav_Pose();

private:
    rviz::RenderPanel *render_panel_;
    rviz::VisualizationManager *manger_;
    rviz::Display *Grid_ = nullptr;
    rviz::Display *TF_ = nullptr;
    rviz::Display *LaserScan_ = nullptr;
    rviz::Display *RobotModel_ = nullptr;
    rviz::Display *Map_ = nullptr;
    rviz::Display *Path_ = nullptr;
    rviz::ToolManager *tool_manager_;
    rviz::Display *Global_Map_ = nullptr;
    rviz::Display *Global_Path_ = nullptr;
    rviz::Display *Local_Map_ = nullptr;
    rviz::Display *Local_Path_ = nullptr;
     rviz::Display* Marker_ = nullptr;

};

#endif // QRVIZ_HPP
