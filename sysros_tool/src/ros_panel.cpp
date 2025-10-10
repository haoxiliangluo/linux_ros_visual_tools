#include "ros_panel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>

// 目前仍使用 bash -lc 调用 ROS 指令，如后续需要可统一封装。
static QString shellWrap(const QString& cmd) { return QStringLiteral("bash -lc \"%1\"").arg(cmd); }

RosPanel::RosPanel(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);

    // --- roscore 控制 ---------------------------------------------------------
    auto* coreRow = new QHBoxLayout();
    startCoreBtn_ = new QPushButton(tr("启动 roscore"), this);
    stopCoreBtn_ = new QPushButton(tr("停止 roscore"), this);
    coreRow->addWidget(startCoreBtn_);
    coreRow->addWidget(stopCoreBtn_);
    coreRow->addStretch();

    // --- roslaunch 命令输入区 -------------------------------------------------
    auto* launchRow = new QHBoxLayout();
    launchEdit_ = new QLineEdit(this);
    launchEdit_->setPlaceholderText(tr("如: turtlebot3_gazebo turtlebot3_world.launch"));
    launchBtn_ = new QPushButton(tr("roslaunch"), this);
    launchRow->addWidget(launchEdit_);
    launchRow->addWidget(launchBtn_);

    // --- rostopic/rosrun 任意命令输入区 --------------------------------------
    auto* topicRow = new QHBoxLayout();
    rostopicEdit_ = new QLineEdit(this);
    rostopicEdit_->setPlaceholderText(tr("如: rostopic list 或 rostopic hz /camera/rgb/image_raw"));
    rostopicBtn_ = new QPushButton(tr("运行 rostopic/rosrun"), this);
    topicRow->addWidget(rostopicEdit_);
    topicRow->addWidget(rostopicBtn_);

    output_ = new QTextEdit(this);
    output_->setReadOnly(true);

    layout->addLayout(coreRow);
    layout->addLayout(launchRow);
    layout->addLayout(topicRow);
    layout->addWidget(output_);

    connect(startCoreBtn_, &QPushButton::clicked, this, &RosPanel::startRoscore);
    connect(stopCoreBtn_, &QPushButton::clicked, this, &RosPanel::stopRoscore);
    connect(launchBtn_, &QPushButton::clicked, this, &RosPanel::runRoslaunch);
    connect(rostopicBtn_, &QPushButton::clicked, this, &RosPanel::runRostopic);

    roscore_.setProcessChannelMode(QProcess::MergedChannels);
    rosCmd_.setProcessChannelMode(QProcess::MergedChannels);

    connect(&roscore_, &QProcess::readyReadStandardOutput, [this]() {
        output_->append(QString::fromUtf8(roscore_.readAllStandardOutput()));
    });
    connect(&roscore_, &QProcess::readyReadStandardError, [this]() {
        output_->append(QString::fromUtf8(roscore_.readAllStandardError()));
    });
    connect(&rosCmd_, &QProcess::readyReadStandardOutput, [this]() {
        output_->append(QString::fromUtf8(rosCmd_.readAllStandardOutput()));
    });
    connect(&rosCmd_, &QProcess::readyReadStandardError, [this]() {
        output_->append(QString::fromUtf8(rosCmd_.readAllStandardError()));
    });
}

void RosPanel::startRoscore() {
    if (roscore_.state() != QProcess::NotRunning) return;
    roscore_.start("bash", {"-lc", "roscore"});
}

void RosPanel::stopRoscore() {
    if (roscore_.state() == QProcess::Running) {
        // 直接 kill() 相当于发送 SIGKILL，可根据需要替换为 terminate()。
        roscore_.kill();
    }
}

void RosPanel::runRoslaunch() {
    auto text = launchEdit_->text().trimmed();
    if (text.isEmpty()) return;
    // allow: pkg file.launch [args]
    rosCmd_.start("bash", {"-lc", QString("roslaunch %1").arg(text)});
}

void RosPanel::runRostopic() {
    auto text = rostopicEdit_->text().trimmed();
    if (text.isEmpty()) return;
    rosCmd_.start("bash", {"-lc", text});
}
