#ifndef LOGINWIDGET_HPP
#define LOGINWIDGET_HPP

#include <QWidget>
#include <QMessageBox>
//#include "include/demo04_ros_qt/main_window.hpp"

namespace Ui {
class LoginWidget;
}

class LoginWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWidget(QWidget *parent = nullptr);
    ~LoginWidget();
//    demo04_ros_qt::MainWindow *mywindow = nullptr;

signals:
    void login(); //登录主界面信号
    void close_window(); //关闭登录界面信号

public slots:
    //void btn_clear_clicked(); //重置按钮按下后触发的事件
    void btn_log_clicked(); //登录按钮按下后触发的事件
    void slot_set_image(); //设置头像

private:
    Ui::LoginWidget *ui;
    QString m_username;  // 自己设定的账号
    QString m_password;  // 自己设定的密码
};

#endif // LOGINWIDGET_HPP
