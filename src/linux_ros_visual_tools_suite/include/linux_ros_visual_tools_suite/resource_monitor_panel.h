#pragma once
#include "module_base.h"
#include <QProgressBar>
#include <QLabel>
#include <QTimer>

class ResourceMonitorPanel : public ModuleBase {
    Q_OBJECT
public:
    explicit ResourceMonitorPanel(QWidget* parent = nullptr);
private slots:
    void updateStats();
private:
    QProgressBar* cpuBar_{};
    QProgressBar* memBar_{};
    QLabel* cpuLbl_{};
    QLabel* memLbl_{};
    QTimer timer_;
    quint64 lastIdle_ = 0;
    quint64 lastTotal_ = 0;
};
