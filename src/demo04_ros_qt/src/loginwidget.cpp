#include "../include/demo04_ros_qt/loginwidget.hpp"
#include "ui_loginwidget.h"

LoginWidget::LoginWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoginWidget)
{
    ui->setupUi(this);
//    int argc;
//    char **argv;
    this->setStyleSheet("background-color:rgb(255, 255, 255);");
    this->setWindowIcon(QIcon(":/images/icon.png"));
    //   :/images/madala.jpeg
    this->setWindowTitle("登陆界面");
    this->resize(400,200);
    this->move(800,400);
//    mywindow = new demo04_ros_qt::MainWindow(argc,argv);
//    connect(this,&LoginWidget::login,mywindow,&QMainWindow::show);
    ui->lineEdit_mima->setEchoMode(QLineEdit::Password);//输入的时候就显示圆点
    m_username = "3541496277";
    m_password = "123456";
//    ui->label_image->setPixmap(pix_1);
//    if(ui->lineEdit_zhanghao->text() == m_username && ui->lineEdit_mima->text() == m_password)
//    {
//        ui->label_image->setPixmap(pix_1);
//    }
//    ui->label_image->setPixmap(QPixmap(":/images/madala.jpeg"));
//    connect(ui->lineEdit_zhanghao,&QLineEdit::editingFinished,[=](){
//        // 从输入框获取账号
//        QString name = ui->lineEdit_zhanghao->text();
//        // 从输入框获取密码
//        QString password = ui->lineEdit_mima->text();
//        //账号和密码匹配正确
//        if (name == m_username && password == m_password)
//        {
//            ui->label_image->setPixmap(pix_1);
//            ui->label_image->setPixmap();
//        }
//        else // 账号或密码错误
//            QMessageBox::warning(this, "警告","账号或密码错误!");
//            ui->label_image->setText("image");
//    });

    QPixmap pix_2(":/images/test.jpg");
    QPixmap pix_3 = pix_2.scaled(ui->label_image->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->label_image->setPixmap(pix_3);
    connect(ui->lineEdit_zhanghao,&QLineEdit::textChanged,this,&LoginWidget::slot_set_image);
    connect(ui->lineEdit_mima,&QLineEdit::textChanged,this,&LoginWidget::slot_set_image);
    //登陆按钮
    connect(ui->btn_login,&QPushButton::clicked,this,&LoginWidget::btn_log_clicked);
    // 发出信号后关闭登录窗口的信号槽连接
    connect(this,&LoginWidget::close_window,this,&LoginWidget::close);
    //退出按钮
    connect(ui->btn_quit,&QPushButton::clicked,[=](){
        this->hide();
    });
}

LoginWidget::~LoginWidget()
{
    delete ui;
}

void LoginWidget::slot_set_image()
{
    QPixmap pix(":/images/madala.jpeg");
    QPixmap pix_1 = pix.scaled(ui->label_image->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPixmap pix_2(":/images/test.jpg");
    QPixmap pix_3 = pix_2.scaled(ui->label_image->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    // 从输入框获取账号
    QString name = ui->lineEdit_zhanghao->text();
    // 从输入框获取密码
    QString password = ui->lineEdit_mima->text();
    if(name == m_username && password == m_password)
    {
        ui->label_image->setPixmap(pix_1);
    }
    else
    {
        ui->label_image->setPixmap(pix_3);
//        ui->label_image->setText("头像");
    }
}

void LoginWidget::btn_log_clicked()
{
//    emit login();
//    emit close_window();
    // 从输入框获取账号
    QString name = ui->lineEdit_zhanghao->text();
    // 从输入框获取密码
    QString password = ui->lineEdit_mima->text();

    //账号和密码匹配正确
    if (name == m_username && password == m_password)
    {
        emit(login());
        emit(close_window());
//        ui->label_image->setPixmap();
    }
    else // 账号或密码错误
        QMessageBox::warning(this, "警告","账号或密码错误!");
}
