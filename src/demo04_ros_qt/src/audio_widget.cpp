#include "../include/demo04_ros_qt/audio_widget.h"
#include "ui_audio_widget.h"
#include "../include/demo04_ros_qt/audio.h"
#include "../include/demo04_ros_qt/speech.h"

Audio *audio;

Audio_Widget::Audio_Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Audio_Widget)
{
    ui->setupUi(this);

    ui->pushButton->setText("按住说话");
    this->setWindowTitle("语音识别");

    connect(ui->btn_start,&QPushButton::clicked,this,[=](){
        emit robot_start(text);
    });

    connect(ui->textEdit,&QTextEdit::textChanged,[=](){
        str = ui->textEdit->toPlainText();
//        qDebug()<<str;
    });
    connect(ui->btn_start,&QPushButton::clicked,this,[=](){
        emit robot_start(str);
    });
}

Audio_Widget::~Audio_Widget()
{
    delete ui;
}

void Audio_Widget::on_pushButton_pressed()
{
    ui->pushButton->setText("松开识别");
    audio = new Audio();
    audio->start_Audio("/home/bobac3/qt_ws/src/demo04_ros_qt/Audio/1.pcm");
}

void Audio_Widget::on_pushButton_released()
{
    //停止录音
    audio->stop_Audio();
    ui->pushButton->setText("识别中");
    //开始识别
    Speech m_speech;
    text = m_speech.speechIdentify("/home/bobac3/qt_ws/src/demo04_ros_qt/Audio/1.pcm");
    ui->textEdit->setText(text);
    ui->pushButton->setText("按住说话");
}

void Audio_Widget::on_btn_clear_clicked()
{
    ui->textEdit->clear();
}


