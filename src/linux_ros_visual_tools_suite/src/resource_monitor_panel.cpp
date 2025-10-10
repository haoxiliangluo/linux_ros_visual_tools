#include "linux_ros_visual_tools_suite/resource_monitor_panel.h"
#include <QHBoxLayout>
#include <QFile>

static bool readCpu(quint64& idle, quint64& total) {
    QFile f("/proc/stat");
    if (!f.open(QIODevice::ReadOnly)) return false;
    auto first = QString::fromUtf8(f.readLine());
    auto parts = first.simplified().split(' ');
    if (parts.size() < 5) return false;
    quint64 user = parts[1].toULongLong();
    quint64 nice = parts[2].toULongLong();
    quint64 system = parts[3].toULongLong();
    quint64 idleVal = parts[4].toULongLong();
    idle = idleVal;
    total = user + nice + system + idleVal;
    return true;
}

static bool readMem(double& usedPct) {
    QFile f("/proc/meminfo");
    if (!f.open(QIODevice::ReadOnly)) return false;
    auto lines = QString::fromUtf8(f.readAll()).split('\n', QString::SkipEmptyParts);
    qint64 memTotal = 0, memAvailable = 0;
    for (auto& l : lines) {
        if (l.startsWith("MemTotal:")) memTotal = l.split(QRegExp("\\s+"))[1].toLongLong();
        if (l.startsWith("MemAvailable:")) memAvailable = l.split(QRegExp("\\s+"))[1].toLongLong();
    }
    if (memTotal <= 0) return false;
    usedPct = 100.0 * (1.0 - double(memAvailable) / double(memTotal));
    return true;
}

ResourceMonitorPanel::ResourceMonitorPanel(QWidget* parent)
    : ModuleBase(tr("资源监控"), parent) {
    auto* v = qobject_cast<QVBoxLayout*>(layout());

    auto* cpuRow = new QHBoxLayout();
    cpuLbl_ = new QLabel(tr("CPU:"), this);
    cpuBar_ = new QProgressBar(this);
    cpuBar_->setRange(0, 100);
    cpuRow->addWidget(cpuLbl_);
    cpuRow->addWidget(cpuBar_);

    auto* memRow = new QHBoxLayout();
    memLbl_ = new QLabel(tr("内存:"), this);
    memBar_ = new QProgressBar(this);
    memBar_->setRange(0, 100);
    memRow->addWidget(memLbl_);
    memRow->addWidget(memBar_);

    v->addLayout(cpuRow);
    v->addLayout(memRow);
    v->addStretch();

    connect(&timer_, &QTimer::timeout, this, &ResourceMonitorPanel::updateStats);
    timer_.start(1000);
}

void ResourceMonitorPanel::updateStats() {
    quint64 idle=0, total=0;
    if (readCpu(idle, total)) {
        if (lastTotal_ != 0) {
            quint64 idleDiff = idle - lastIdle_;
            quint64 totalDiff = total - lastTotal_;
            double usage = 100.0 * (1.0 - double(idleDiff) / double(totalDiff == 0 ? 1 : totalDiff));
            cpuBar_->setValue(int(usage + 0.5));
            cpuLbl_->setText(tr("CPU: %1% ").arg(usage, 0, 'f', 1));
        }
        lastIdle_ = idle;
        lastTotal_ = total;
    }

    double memUsed = 0.0;
    if (readMem(memUsed)) {
        memBar_->setValue(int(memUsed + 0.5));
        memLbl_->setText(tr("内存: %1% ").arg(memUsed, 0, 'f', 1));
    }
}
