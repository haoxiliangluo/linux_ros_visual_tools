/**
 * @file /include/demo04_ros_qt/qnode.hpp
 *
 * @brief Communications central!
 *
 * @date February 2011
 **/
/*****************************************************************************
** Ifdefs
*****************************************************************************/

#ifndef demo04_ros_qt_QNODE_HPP_
#define demo04_ros_qt_QNODE_HPP_

/*****************************************************************************
** Includes
*****************************************************************************/

// To workaround boost/qt4 problems that won't be bugfixed. Refer to
//    https://bugreports.qt.io/browse/QTBUG-22829
#ifndef Q_MOC_RUN
#include <ros/ros.h>
#endif
#include <string>
#include <QThread>
#include <QStringListModel>
#include <geometry_msgs/Twist.h>
#include <std_msgs/Float32.h>
#include <nav_msgs/Odometry.h>
#include <image_transport/image_transport.h>
#include <cv_bridge/cv_bridge.h>
#include <sensor_msgs/image_encodings.h>
#include <QImage>
#include <geometry_msgs/PoseWithCovarianceStamped.h>
#include <geometry_msgs/PoseStamped.h>
#include <visualization_msgs/Marker.h>
#include <boost/thread.hpp>
#include <std_msgs/Bool.h>
#include <actionlib/client/simple_action_client.h>
#include <move_base_msgs/MoveBaseAction.h>
#include <move_base_msgs/MoveBaseGoal.h>
#include "chrono"


/*****************************************************************************
** Namespaces
*****************************************************************************/

namespace demo04_ros_qt {

/*****************************************************************************
** Class
*****************************************************************************/

class QNode : public QThread {
    Q_OBJECT
public:
	QNode(int argc, char** argv );
	virtual ~QNode();
	bool init();
	bool init(const std::string &master_url, const std::string &host_url);
	void run();

	/*********************
	** Logging
	**********************/
	enum LogLevel {
	         Debug,
	         Info,
	         Warn,
	         Error,
	         Fatal
	 };

	QStringListModel* loggingModel() { return &logging_model; }
	void log( const LogLevel &level, const std::string &msg);
    //显示话题
    QMap<QString,QString> get_topic_list();
    //图像话题回调函数
    void imageCallback(const sensor_msgs::ImageConstPtr &msg);
    //订阅图像话题
    void sub_image(QString topic_name);
    QImage Mat2QImage(cv::Mat const& src);
    //一键停止
    void cmd_stop();
    //运动控制
    void move_base(char k,float speed_linear,float speed_trun);
    //仪表盘
    void odom_callback(const nav_msgs::Odometry &msg);
    //amcl_pose回调函数
    void amcl_pose_callback(const geometry_msgs::PoseWithCovarianceStamped &msg);
    //发布导航目标点
    void set_goal(double x,double y,double z);
    //single_goal回调函数
    void single_goal_callback(const geometry_msgs::PoseStamped::ConstPtr& msg);
    //points_goal回调函数
    void points_goal_callback(const geometry_msgs::PoseStamped::ConstPtr& msg);
    //是否开启多线程巡航
    void run_points_nav(bool flag);
    void run_points_nav_callback(const std_msgs::Bool::ConstPtr& msg);
    void get_points_nav_info(std::vector<geometry_msgs::Pose> pose_list,int times,int stop_time,bool next_state);
    void pub_points_nav_start_flag(bool flag);
    void set_points_nav_next_btn_click();
    void set_stop_points_nav(bool flag);
    //power 回调函数
    void power_callback(const std_msgs::Float32 &msg);
    //左右移动
    void left_cmd_vel();
    void right_cmd_vel();
    void left_cmd_vel_1(float m);
    void right_cmd_vel_1(float m);


Q_SIGNALS:
	void loggingUpdated();
    void rosShutdown();
    //仪表盘信号
    void speed_vel(float,float);
    //图像话题信号
    void image_val(QImage);
    //坐标信号
    void position(double x,double y,double z);
    void position_one_point(double x,double y,double z);
    void points_nav_position(double x,double y,double z);
    //电量信号
    void power_vel(float);

private:
	int init_argc;
	char** init_argv;
//    ros::Publisher chatter_publisher;
    ros::Publisher cmd_pub;
    ros::Publisher goal_pub;
    ros::Publisher marker_pub;
    QStringListModel logging_model;
    ros::Subscriber odom_sub;
    ros::Subscriber amcl_pose_sub;
    ros::Subscriber single_goal_sub;
    ros::Subscriber points_goal_sub;
    ros::Subscriber power_sub;
    image_transport::Subscriber image_sub;
    //巡航设计
    std::vector<geometry_msgs::Pose> pose_list;
    int  points_nav_times;
    int  points_nav_stop_time;
    bool points_nav_next_state;
    bool points_nav_next_btn_click = false;
    int  run_count_now = 0;
    ros::Publisher points_nav_pub;
    ros::Subscriber points_nav_sub;
    boost::thread* run_points_nav_thread_;
    boost::mutex run_points_nav_mutex_;
    bool stop_points_nav_flag = false; //默认不暂停巡航任务
};

}  // namespace demo04_ros_qt

#endif /* demo04_ros_qt_QNODE_HPP_ */
