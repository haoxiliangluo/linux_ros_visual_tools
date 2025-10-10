#pragma once
#include <QWidget>
class QTableWidget;
class QPushButton;
class QLineEdit;

/**
 * @brief 进程管理页签：列出当前用户/其他用户进程，并提供结束与命令执行功能。
 */
class ProcessPanel : public QWidget {
    Q_OBJECT
public:
    explicit ProcessPanel(QWidget* parent = nullptr);
private slots:
    void refresh();
    void killSelected();
    void runCommand();
private:
    QTableWidget* table_{};
    QPushButton* refreshBtn_{};
    QPushButton* killBtn_{};
    QLineEdit* cmdEdit_{};
    QPushButton* runBtn_{};
};
