/**
 * @file /src/qnode.cpp
 *
 * @brief Ros communication central!
 *
 * @date February 2011
 **/

/*****************************************************************************
** Includes
*****************************************************************************/

#include <ros/ros.h>
#include <ros/network.h>
#include <string>
#include <std_msgs/String.h>
#include <sstream>
#include "../include/demo04_ros_qt/qnode.hpp"

/*****************************************************************************
** Namespaces
*****************************************************************************/

namespace demo04_ros_qt {

/*****************************************************************************
** Implementation
*****************************************************************************/

QNode::QNode(int argc, char** argv ) :
	init_argc(argc),
	init_argv(argv)
	{}

QNode::~QNode() {
    if(ros::isStarted()) {
      ros::shutdown(); // explicitly needed since we use ros::start();
      ros::waitForShutdown();
    }
	wait();
}

bool QNode::init() {
	ros::init(init_argc,init_argv,"demo04_ros_qt");
	if ( ! ros::master::check() ) {
		return false;
	}
	ros::start(); // explicitly needed since our nodehandle is going out of scope.
	ros::NodeHandle n;
	// Add your ros communications here.
//    chatter_publisher = n.advertise<std_msgs::String>("chatter", 1000);
    //速度控制话题
    cmd_pub = n.advertise<geometry_msgs::Twist>("cmd_vel", 1000);
    //发布返航点
    goal_pub = n.advertise<geometry_msgs::PoseStamped>("move_base_simple/goal",1000);
    //Marker
    marker_pub =n.advertise<visualization_msgs::Marker>("marker", 100);
    //仪表盘
    odom_sub = n.subscribe("odom",1000,&QNode::odom_callback,this);
    //amcl
    amcl_pose_sub = n.subscribe("amcl_pose",1000,&QNode::amcl_pose_callback,this);
    //single_goal
    single_goal_sub = n.subscribe("single_goal",1000,&QNode::single_goal_callback,this);
    //多点巡航
    points_nav_pub = n.advertise<std_msgs::Bool>("points_nav_start_flag", 10);
    points_nav_sub = n.subscribe("points_nav_start_flag", 10, &QNode::run_points_nav_callback,this);
    points_goal_sub=n.subscribe("points_goal", 100, &QNode::points_goal_callback,this);
    //电池电量
    power_sub = n.subscribe("power",1000,&QNode::power_callback,this);
	start();
	return true;
}

bool QNode::init(const std::string &master_url, const std::string &host_url) {
	std::map<std::string,std::string> remappings;
	remappings["__master"] = master_url;
	remappings["__hostname"] = host_url;
	ros::init(remappings,"demo04_ros_qt");
	if ( ! ros::master::check() ) {
		return false;
	}
	ros::start(); // explicitly needed since our nodehandle is going out of scope.
	ros::NodeHandle n;
	// Add your ros communications here.
//    chatter_publisher = n.advertise<std_msgs::String>("chatter", 1000);
    cmd_pub = n.advertise<geometry_msgs::Twist>("cmd_vel", 1000);
    goal_pub = n.advertise<geometry_msgs::PoseStamped>("move_base_simple/goal",1000);
    marker_pub =n.advertise<visualization_msgs::Marker>("marker", 100);
    odom_sub = n.subscribe("odom",1000,&QNode::odom_callback,this);
    amcl_pose_sub = n.subscribe("amcl_pose",1000,&QNode::amcl_pose_callback,this);
    single_goal_sub = n.subscribe("single_goal",1000,&QNode::single_goal_callback,this);
    points_nav_pub = n.advertise<std_msgs::Bool>("points_nav_start_flag", 10);
    points_nav_sub = n.subscribe("points_nav_start_flag", 10, &QNode::run_points_nav_callback,this);
    points_goal_sub=n.subscribe("points_goal", 100, &QNode::points_goal_callback,this);
    power_sub = n.subscribe("power",1000,&QNode::power_callback,this);
    start();
	return true;
}

void QNode::run() {
	ros::Rate loop_rate(1);
    bool sendOnceFlag = false;
//    int count = 0;
	while ( ros::ok() ) {
//        std_msgs::String msg;
//        std::stringstream ss;
//        ss << "hello world " << count;
//        msg.data = ss.str();
//        chatter_publisher.publish(msg);
//        log(Info,std::string("I sent: ")+msg.data);
//        ros::spinOnce();
//        loop_rate.sleep();
//        ++count;
//        if(!sendOnceFlag)
//        {
//          sendOnceFlag = true;
//          log(Info,std::string("Connect Succeed!!!"));
//        }
//        ros::spinOnce();
//        loop_rate.sleep();
        if(!sendOnceFlag)
        {
            sendOnceFlag = true;
            log(Info,std::string("Connect Succeed!!!"));
        }
        ros::spinOnce();
        loop_rate.sleep();
	}
	std::cout << "Ros shutdown, proceeding to close the gui." << std::endl;
	Q_EMIT rosShutdown(); // used to signal the gui for a shutdown (useful to roslaunch)
}


void QNode::log( const LogLevel &level, const std::string &msg) {
	logging_model.insertRows(logging_model.rowCount(),1);
	std::stringstream logging_model_msg;
	switch ( level ) {
		case(Debug) : {
				ROS_DEBUG_STREAM(msg);
				logging_model_msg << "[DEBUG] [" << ros::Time::now() << "]: " << msg;
				break;
		}
		case(Info) : {
				ROS_INFO_STREAM(msg);
				logging_model_msg << "[INFO] [" << ros::Time::now() << "]: " << msg;
				break;
		}
		case(Warn) : {
				ROS_WARN_STREAM(msg);
				logging_model_msg << "[INFO] [" << ros::Time::now() << "]: " << msg;
				break;
		}
		case(Error) : {
				ROS_ERROR_STREAM(msg);
				logging_model_msg << "[ERROR] [" << ros::Time::now() << "]: " << msg;
				break;
		}
		case(Fatal) : {
				ROS_FATAL_STREAM(msg);
				logging_model_msg << "[FATAL] [" << ros::Time::now() << "]: " << msg;
				break;
		}
	}
	QVariant new_row(QString(logging_model_msg.str().c_str()));
	logging_model.setData(logging_model.index(logging_model.rowCount()-1),new_row);
	Q_EMIT loggingUpdated(); // used to readjust the scrollbar
}

void QNode::left_cmd_vel_1(float m)
{
    geometry_msgs::Twist move_cmd;
    move_cmd.linear.x = m;
    move_cmd.linear.y = 0;
    move_cmd.linear.z = 0;
    move_cmd.angular.x = 0;
    move_cmd.linear.y = 0;
    move_cmd.angular.z = 0;
    cmd_pub.publish(move_cmd);
}

void QNode::right_cmd_vel_1(float m)
{
    geometry_msgs::Twist move_cmd;
    move_cmd.linear.x = m;
    move_cmd.linear.y = 0;
    move_cmd.linear.z = 0;
    move_cmd.angular.x = 0;
    move_cmd.linear.y = 0;
    move_cmd.angular.z = 0;
    cmd_pub.publish(move_cmd);
}

void QNode::left_cmd_vel()
{
    geometry_msgs::Twist move_cmd;
    move_cmd.linear.x = 0;
    move_cmd.linear.y = 0;
    move_cmd.linear.z = 0;
    move_cmd.angular.x = 0;
    move_cmd.linear.y = 0;
    move_cmd.angular.z = 1.57;
    cmd_pub.publish(move_cmd);
}

void QNode::right_cmd_vel()
{
    geometry_msgs::Twist move_cmd;
    move_cmd.linear.x = 0;
    move_cmd.linear.y = 0;
    move_cmd.linear.z = 0;
    move_cmd.angular.x = 0;
    move_cmd.linear.y = 0;
    move_cmd.angular.z = -1.57;
    cmd_pub.publish(move_cmd);
}

void QNode::power_callback(const std_msgs::Float32 &msg)
{
    emit power_vel(msg.data);
}

//相关marker
visualization_msgs::Marker arrow;
visualization_msgs::Marker number;
void QNode::single_goal_callback(const geometry_msgs::PoseStamped::ConstPtr& msg)
{
//    static int num =0;
    static int num = 1;
    emit position_one_point(msg->pose.position.x,msg->pose.position.y,msg->pose.orientation.z);

    arrow.header.frame_id =number.header.frame_id= "map";
    arrow.lifetime = number.lifetime= ros::Duration();
    arrow.header.stamp = number.header.stamp=ros::Time::now();
    arrow.ns  = "single_arrows";
    number.ns = "single_numbers";
    //同一个命名空间 id 要不同才会追加
    arrow.id = num;
    number.id = num;
    arrow.type = arrow.ARROW;
    number.type = number.TEXT_VIEW_FACING;
    arrow.action = number.action= visualization_msgs::Marker::ADD;
    arrow.pose = number.pose = msg->pose;
    number.pose.position.z = 1.0;
    arrow.scale.x = 0.8;
    arrow.scale.y = 0.1;
    number.scale.z = 0.5;
    arrow.color.r = number.color.r = 0.00f;
    arrow.color.g = number.color.g = 0.90f;
    arrow.color.b = number.color.b = 0.00f;
    arrow.color.a = number.color.a = 0.8f;
    number.text = std::to_string(num++);
    marker_pub.publish(arrow);
    marker_pub.publish(number);
    //qDebug()<<"test marker pub";
}

visualization_msgs::Marker lineStrip;
void QNode::points_goal_callback(const geometry_msgs::PoseStamped::ConstPtr& msg)
{
//  static int num =0;
    static int num = 1;
  //send points_nav
  emit points_nav_position(msg->pose.position.x,msg->pose.position.y,msg->pose.orientation.z);
  //
  geometry_msgs::Point tempPoint;
  tempPoint.x=msg->pose.position.x;
  tempPoint.y=msg->pose.position.y;
  tempPoint.z=msg->pose.position.z;

  arrow.header.frame_id =number.header.frame_id=lineStrip.header.frame_id= "map";
  arrow.lifetime = number.lifetime= lineStrip.lifetime= ros::Duration();
  arrow.header.stamp = number.header.stamp= lineStrip.header.stamp=ros::Time::now();
  arrow.ns  = "points_arrows";
  number.ns = "points_numbers";
  lineStrip.ns = "points_lineStrips";
  //同一个命名空间 id 要不同才会追加
  arrow.id = num;
  number.id = num;
  lineStrip.id = num;
  arrow.type = arrow.ARROW;
  number.type = number.TEXT_VIEW_FACING;
  lineStrip.type=lineStrip.LINE_STRIP;
  arrow.action = number.action = lineStrip.action= visualization_msgs::Marker::ADD;

  arrow.pose = number.pose = msg->pose;
  lineStrip.points.push_back(tempPoint);
  number.pose.position.z = 1.0;
  arrow.scale.x = 0.8;
  arrow.scale.y = 0.1;
  number.scale.z = 0.5;
  lineStrip.scale.x = 0.08;

  arrow.color.r = number.color.r =lineStrip.color.r = 0.90f;
  arrow.color.g = number.color.g =lineStrip.color.g = 0.00f;
  arrow.color.b = number.color.b =lineStrip.color.b = 0.00f;
  arrow.color.a = number.color.a =lineStrip.color.a = 0.8f;

  number.text = std::to_string(num++);

  marker_pub.publish(arrow);
  marker_pub.publish(number);
  marker_pub.publish(lineStrip);

  //qDebug()<<"test marker pub";
}

//开辟多点巡航的线程
void QNode::run_points_nav_callback(const std_msgs::Bool::ConstPtr& msg)
{
//  qDebug() << "msg->data"<<msg->data;
  run_points_nav_thread_ = new boost::thread(boost::bind(&QNode::run_points_nav, this, msg->data));
}

void QNode::run_points_nav(bool flag)
{
  ros::Time lastTime,nowTime;

  if(flag)
  {
    actionlib::SimpleActionClient<move_base_msgs::MoveBaseAction> nav_client("move_base",true);
    log(Info,std::string("Waiting for move_base action server..."));
    if(!nav_client.waitForServer(ros::Duration(60))) log(Info,std::string("Can't connected to move base server"));

    log(Info,std::string("Connected to move base server"));
    log(Info,std::string("Starting navigation"));

    //多次循环
    for (int i =0 ; i<points_nav_times ; i++) {
      //循环一次所发布的多个导航点
      while(run_count_now < pose_list.size())
      {
        run_points_nav_mutex_.lock();

        static bool run_once_flag = false;
        if(!run_once_flag)
        {
          move_base_msgs::MoveBaseGoal goal;
          goal.target_pose.header.frame_id = "map";
          goal.target_pose.header.stamp = ros::Time::now();
          goal.target_pose.pose = pose_list[run_count_now];
          nav_client.sendGoal(goal);
          //60S内如果不能达到目标点则放弃该目标点
          bool finished_within_time = nav_client.waitForResult(ros::Duration(60));
          if(!finished_within_time)
          {
            nav_client.cancelGoal();
            log(Info,std::string("Timed out achieving goal"));
          }
          else
          {
            //导航成功
            if(nav_client.getState() == actionlib::SimpleClientGoalState::SUCCEEDED)
            {
              log(Info,std::string("This goal succeeded!"));
            }
            //导航失败
            else
            {
              log(Info,std::string("This goal failed!"));
            }
          }
          run_once_flag = true;
          lastTime = nowTime = ros::Time::now();
          //qDebug()<<"ros::Time::now()"<<nowTime.toSec();
        }

        //默认不暂停巡航任务
        if(!stop_points_nav_flag)
        {
          //没选择-默认自动下一个节点
          if(!points_nav_next_state)
          {
            if(nowTime.toSec() - lastTime.toSec() < points_nav_stop_time)
            {
              nowTime = ros::Time::now();
            }
            else
            {
              run_count_now++;
              run_once_flag = false;
            }
          }
          else //选择-手动下一个节点
          {
            if(points_nav_next_btn_click)
            {
              run_count_now++;
              points_nav_next_btn_click = false;
              run_once_flag = false;
            }
          }
        }

        run_points_nav_mutex_.unlock();
      }
      run_count_now = 0;
    }
    log(Info,std::string("The Cycle Goals is over"));
    pose_list.clear();
  }
}

//获得多点巡航的目标信息
void QNode::get_points_nav_info(std::vector<geometry_msgs::Pose> points_list,int times,int stop_time,bool next_state)
{
  run_points_nav_mutex_.lock();
  pose_list = points_list;

//  qDebug()<<"pose_list"<<pose_list.size();
//  qDebug()<<"Test"<<pose_list[0].position.x<<pose_list[0].position.y;

  points_nav_times = times;
  points_nav_stop_time = stop_time;
  points_nav_next_state = next_state;

  run_points_nav_mutex_.unlock();
//  qDebug()<<"points_nav_times"<<points_nav_times;
//  qDebug()<<"points_nav_stop_time"<<points_nav_stop_time;
//  qDebug()<<"points_nav_next_state"<<points_nav_next_state;
}

//发布多点导航开始标志
void QNode::pub_points_nav_start_flag(bool flag)
{
  std_msgs::Bool sendBool;
  sendBool.data = flag;
  points_nav_pub.publish(sendBool);
}

//多点巡航-下一站按钮状态
void QNode::set_points_nav_next_btn_click()
{
  run_points_nav_mutex_.lock();
  points_nav_next_btn_click = true;
  run_points_nav_mutex_.unlock();
}

//停止多点巡航
void QNode::set_stop_points_nav(bool flag)
{
  run_points_nav_mutex_.lock();
  stop_points_nav_flag = flag;
  run_points_nav_mutex_.unlock();
}

void QNode::set_goal(double x, double y, double z)
{
    geometry_msgs::PoseStamped goal;
    //设置frame
    goal.header.frame_id = "map";
    //设置时刻
    goal.header.stamp = ros::Time::now();
    goal.pose.position.x = x;
    goal.pose.position.y = y;
    goal.pose.orientation.z = z;
    goal_pub.publish(goal);
}

void QNode::amcl_pose_callback(const geometry_msgs::PoseWithCovarianceStamped &msg)
{
    emit position(msg.pose.pose.position.x,msg.pose.pose.position.y,msg.pose.pose.orientation.z);
}

//获取话题列表
QMap<QString,QString> QNode::get_topic_list()
{
    ros::master::V_TopicInfo topic_list;
    ros::master::getTopics(topic_list);
    QMap<QString,QString> res;
    for(auto topic:topic_list)
    {
        res.insert(QString::fromStdString(topic.name),QString::fromStdString(topic.datatype));
    }
    return res;
}

//图像话题回调函数
void QNode::imageCallback(const sensor_msgs::ImageConstPtr &msg)
{
    cv_bridge::CvImagePtr cv_ptr;

    try
      {
        //深拷贝转换为opencv类型
        cv_ptr = cv_bridge::toCvCopy(msg, msg->encoding);
        QImage im = Mat2QImage(cv_ptr->image);
        emit image_val(im);
      }
      catch (cv_bridge::Exception& e)
      {

        log(Error,("video frame0 exception: "+QString(e.what())).toStdString());
        return;
      }
}

QImage QNode::Mat2QImage(cv::Mat const& src)
{
  QImage dest(src.cols, src.rows, QImage::Format_ARGB32);

  const float scale = 255.0;

  if (src.depth() == CV_8U) {
    if (src.channels() == 1) {
      for (int i = 0; i < src.rows; ++i) {
        for (int j = 0; j < src.cols; ++j) {
          int level = src.at<quint8>(i, j);
          dest.setPixel(j, i, qRgb(level, level, level));
        }
      }
    } else if (src.channels() == 3) {
      for (int i = 0; i < src.rows; ++i) {
        for (int j = 0; j < src.cols; ++j) {
          cv::Vec3b bgr = src.at<cv::Vec3b>(i, j);
          dest.setPixel(j, i, qRgb(bgr[2], bgr[1], bgr[0]));
        }
      }
    }
  } else if (src.depth() == CV_32F) {
    if (src.channels() == 1) {
      for (int i = 0; i < src.rows; ++i) {
        for (int j = 0; j < src.cols; ++j) {
          int level = scale * src.at<float>(i, j);
          dest.setPixel(j, i, qRgb(level, level, level));
        }
      }
    } else if (src.channels() == 3) {
      for (int i = 0; i < src.rows; ++i) {
        for (int j = 0; j < src.cols; ++j) {
          cv::Vec3f bgr = scale * src.at<cv::Vec3f>(i, j);
          dest.setPixel(j, i, qRgb(bgr[2], bgr[1], bgr[0]));
        }
      }
    }
  }

  return dest;
}

//订阅图像话题
void QNode::sub_image(QString topic_name)
{
    ros::NodeHandle n;
    image_transport::ImageTransport it_(n);
    image_sub = it_.subscribe(topic_name.toStdString(),1000,&QNode::imageCallback,this);
}

//一键停止
void QNode::cmd_stop()
{
    geometry_msgs::Twist twist;
    twist.linear.x = 0;
    twist.linear.y = 0;
    twist.linear.z = 0;
    twist.angular.x = 0;
    twist.angular.y = 0;
    twist.angular.z = 0;
    cmd_pub.publish(twist);
}

//仪表盘
void QNode::odom_callback(const nav_msgs::Odometry &msg)
{
    emit speed_vel(msg.twist.twist.linear.x,msg.twist.twist.linear.y);
}

//发布机器人速度控制
 void QNode::move_base(char k,float speed_linear,float speed_trun)
 {
     std::map<char, std::vector<float>> moveBindings
     {
       {'i', {1, 0, 0, 0}},
       {'o', {1, 0, 0, -1}},
       {'j', {0, 0, 0, 1}},
       {'l', {0, 0, 0, -1}},
       {'u', {1, 0, 0, 1}},
       {',', {-1, 0, 0, 0}},
       {'.', {-1, 0, 0, 1}},
       {'m', {-1, 0, 0, -1}},
       {'O', {1, -1, 0, 0}},
       {'I', {1, 0, 0, 0}},
       {'J', {0, 1, 0, 0}},
       {'L', {0, -1, 0, 0}},
       {'U', {1, 1, 0, 0}},
       {'<', {-1, 0, 0, 0}},
       {'>', {-1, -1, 0, 0}},
       {'M', {-1, 1, 0, 0}},
       {'t', {0, 0, 1, 0}},
       {'b', {0, 0, -1, 0}},
       {'k', {0, 0, 0, 0}},
       {'K', {0, 0, 0, 0}}
     };
     char key=k;
     //计算是往哪个方向
     float x = moveBindings[key][0];
     float y = moveBindings[key][1];
     float z = moveBindings[key][2];
     float th = moveBindings[key][3];
     //计算线速度和角速度
     float speed = speed_linear;
     float turn = speed_trun;
     // Update the Twist message
     geometry_msgs::Twist twist;
    twist.linear.x = x * speed;
    twist.linear.y = y * speed;
    twist.linear.z = z * speed;

    twist.angular.x = 0;
    twist.angular.y = 0;
    twist.angular.z = th * turn;

    // Publish it and resolve any remaining callbacks
    cmd_pub.publish(twist);
    ros::spinOnce();

 }


}  // namespace demo04_ros_qt
