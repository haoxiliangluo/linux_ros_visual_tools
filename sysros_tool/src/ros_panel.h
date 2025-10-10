#pragma once
#include <QWidget>
#include <QProcess>
class QPushButton;
class QLineEdit;
class QTextEdit;

/**
 * @brief ROS 辅助页签：简化 roscore / roslaunch / rostopic 的调用流程。
 */
class RosPanel : public QWidget {
    Q_OBJECT
public:
    explicit RosPanel(QWidget* parent = nullptr);
private slots:
    void startRoscore();
    void stopRoscore();
    void runRoslaunch();
    void runRostopic();
private:
    QProcess roscore_;
    QProcess rosCmd_;
    QPushButton* startCoreBtn_{};
    QPushButton* stopCoreBtn_{};
    QLineEdit* launchEdit_{};
    QPushButton* launchBtn_{};
    QLineEdit* rostopicEdit_{};
    QPushButton* rostopicBtn_{};
    QTextEdit* output_{};
};
