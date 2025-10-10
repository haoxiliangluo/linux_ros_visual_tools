#include "resource_panel.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProgressBar>
#include <QLabel>
#include <QPushButton>
#include <QFile>
#include <QRegExp>
#include <QStringList>
#include <QStandardPaths>
#include <QProcess>
#include <QMessageBox>
#include <QFont>
#include <QDateTime>
#include <QHeaderView>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QPainter>
#include <QAbstractItemView>

#include <algorithm>

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

// --- 内部工具函数 -----------------------------------------------------------------

// 将连续空格拆分为字段，避免空字符串干扰。
static QStringList splitFields(const QString& text) {
    const auto raw = text.split(QRegExp("\\s+"));
    QStringList result;
    result.reserve(raw.size());
    for (const auto& part : raw) {
        if (!part.isEmpty()) {
            result.append(part);
        }
    }
    return result;
}

// 将字节数转换为带单位的可读字符串。
static QString formatBytes(double bytes) {
    const double kb = 1024.0;
    const double mb = kb * 1024.0;
    const double gb = mb * 1024.0;
    if (bytes >= gb) return QObject::tr("%1 GB").arg(bytes / gb, 0, 'f', 2);
    if (bytes >= mb) return QObject::tr("%1 MB").arg(bytes / mb, 0, 'f', 2);
    if (bytes >= kb) return QObject::tr("%1 KB").arg(bytes / kb, 0, 'f', 2);
    return QObject::tr("%1 B").arg(bytes, 0, 'f', 0);
}

// 从 /proc/meminfo 读取内存使用情况。
static bool readMem(double& usedPct, double& usedBytes, double& totalBytes) {
    QFile f("/proc/meminfo");
    if (!f.open(QIODevice::ReadOnly)) return false;
    const auto raw = QString::fromUtf8(f.readAll()).split('\n');
    QStringList lines;
    for (const auto& line : raw) {
        if (!line.trimmed().isEmpty()) {
            lines.append(line);
        }
    }
    qint64 memTotal = 0, memAvailable = 0;
    for (const auto& l : lines) {
        if (l.startsWith("MemTotal:")) memTotal = l.split(QRegExp("\\s+"))[1].toLongLong();
        if (l.startsWith("MemAvailable:")) memAvailable = l.split(QRegExp("\\s+"))[1].toLongLong();
    }
    if (memTotal <= 0) return false;
    const qint64 memUsed = memTotal - memAvailable;
    usedPct = 100.0 * (double(memUsed) / double(memTotal));
    totalBytes = memTotal * 1024.0; // kB -> bytes
    usedBytes = memUsed * 1024.0;
    return true;
}

// 从 /proc/stat 的第一行获取 CPU 累积时间片。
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

// 读取一/五/十五分钟的平均负载。
static bool readLoadAvg(double& one, double& five, double& fifteen) {
    QFile f("/proc/loadavg");
    if (!f.open(QIODevice::ReadOnly)) return false;
    const auto parts = splitFields(QString::fromUtf8(f.readLine()));
    if (parts.size() < 3) return false;
    one = parts[0].toDouble();
    five = parts[1].toDouble();
    fifteen = parts[2].toDouble();
    return true;
}

// 聚合 /proc/net/dev 中除 lo 外所有网卡的收/发字节数。
static bool readNet(QHash<QString, QPair<quint64, quint64>>& ifaceBytes) {
    QFile f("/proc/net/dev");
    if (!f.open(QIODevice::ReadOnly)) return false;
    ifaceBytes.clear();
    f.readLine();
    f.readLine();
    while (!f.atEnd()) {
        const QString line = QString::fromUtf8(f.readLine());
        if (!line.contains(':')) continue;
        const auto parts = line.split(':');
        if (parts.size() < 2) continue;
        const QString iface = parts[0].trimmed();
        if (iface == "lo" || iface.isEmpty()) continue;
        const QString data = parts[1].trimmed();
        const auto fields = splitFields(data);
        if (fields.size() < 9) continue;
        ifaceBytes.insert(iface, qMakePair(fields[0].toULongLong(), fields[8].toULongLong()));
    }
    return !ifaceBytes.isEmpty();
}

ResourcePanel::ResourcePanel(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);

    // --- CPU 区域 --------------------------------------------------------------
    auto* cpuGroup = new QVBoxLayout();
    cpuLbl_ = new QLabel(tr("CPU:"), this);
    QFont labelFont = cpuLbl_->font();
    labelFont.setPointSizeF(labelFont.pointSizeF() * 1.2);
    cpuLbl_->setFont(labelFont);
    cpuBar_ = new QProgressBar(this);
    cpuBar_->setRange(0, 100);
    cpuBar_->setFormat(tr("%p%"));
    cpuBar_->setTextVisible(true);
    loadLbl_ = new QLabel(tr("平均负载: --"), this);
    loadLbl_->setFont(labelFont);
    cpuGroup->addWidget(cpuLbl_);
    cpuGroup->addWidget(cpuBar_);
    cpuGroup->addWidget(loadLbl_);

    // --- 内存区域 --------------------------------------------------------------
    auto* memGroup = new QVBoxLayout();
    memLbl_ = new QLabel(tr("内存:"), this);
    memLbl_->setFont(labelFont);
    memBar_ = new QProgressBar(this);
    memBar_->setRange(0, 100);
    memBar_->setFormat(tr("%p%"));
    memBar_->setTextVisible(true);
    memGroup->addWidget(memLbl_);
    memGroup->addWidget(memBar_);

    // --- 网络表格 & 折线图 ----------------------------------------------------
    auto* netGroup = new QVBoxLayout();
    netTable_ = new QTableWidget(this);
    netTable_->setColumnCount(4);
    netTable_->setHorizontalHeaderLabels({tr("网卡"), tr("上行"), tr("下行"), tr("总计")});
    netTable_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    for (int col = 1; col < netTable_->columnCount(); ++col) {
        netTable_->horizontalHeader()->setSectionResizeMode(col, QHeaderView::ResizeToContents);
    }
    netTable_->setSelectionMode(QAbstractItemView::NoSelection);
    netTable_->setFocusPolicy(Qt::NoFocus);
    netTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    netTable_->setAlternatingRowColors(true);

    auto* netChart = new QtCharts::QChart();
    netTxSeries_ = new QtCharts::QLineSeries(this);
    netTxSeries_->setName(tr("上行"));
    netRxSeries_ = new QtCharts::QLineSeries(this);
    netRxSeries_->setName(tr("下行"));
    netChart->addSeries(netTxSeries_);
    netChart->addSeries(netRxSeries_);
    netAxisX_ = new QtCharts::QValueAxis();
    netAxisX_->setRange(0, 60);
    netAxisX_->setTitleText(tr("时间 (秒)"));
    netAxisX_->setLabelFormat("%d");
    netAxisY_ = new QtCharts::QValueAxis();
    netAxisY_->setRange(0, 1024);
    netAxisY_->setTitleText(tr("速率 (B/s)"));
    netAxisY_->setLabelFormat("%.0f");
    netChart->addAxis(netAxisX_, Qt::AlignBottom);
    netChart->addAxis(netAxisY_, Qt::AlignLeft);
    netTxSeries_->attachAxis(netAxisX_);
    netTxSeries_->attachAxis(netAxisY_);
    netRxSeries_->attachAxis(netAxisX_);
    netRxSeries_->attachAxis(netAxisY_);
    netChart->legend()->setVisible(true);
    netChart->legend()->setAlignment(Qt::AlignBottom);

    netChartView_ = new QtCharts::QChartView(netChart, this);
    netChartView_->setRenderHint(QPainter::Antialiasing);
    netChartView_->setMinimumHeight(220);

    netGroup->addWidget(netTable_);
    netGroup->addWidget(netChartView_);

    // --- 外部 GNOME 资源监视器按钮 -------------------------------------------
    auto* buttonRow = new QHBoxLayout();
    buttonRow->addStretch();
    openMonitorBtn_ = new QPushButton(tr("打开 GNOME 资源监视器"), this);
    openMonitorBtn_->setToolTip(tr("启动 GNOME System Monitor 的资源页面 (需要桌面环境/X 服务器)"));
    buttonRow->addWidget(openMonitorBtn_);

    layout->addLayout(cpuGroup);
    layout->addLayout(memGroup);
    layout->addLayout(netGroup);
    layout->addLayout(buttonRow);
    layout->addStretch();

    connect(&timer_, &QTimer::timeout, this, &ResourcePanel::tick);
    timer_.start(1000);
    connect(openMonitorBtn_, &QPushButton::clicked, this, &ResourcePanel::openSystemMonitor);
}

// 定时器回调：刷新所有资源指标。
void ResourcePanel::tick() {
    quint64 idle = 0, total = 0;
    if (readCpu(idle, total)) {
        if (lastTotal_ != 0) {
            const quint64 idleDiff = idle - lastIdle_;
            const quint64 totalDiff = total - lastTotal_;
            if (totalDiff != 0) {
                const double usage = 100.0 * (1.0 - double(idleDiff) / double(totalDiff));
                cpuBar_->setValue(int(usage + 0.5));
                cpuLbl_->setText(tr("CPU: %1% ").arg(usage, 0, 'f', 1));
            }
        }
        lastIdle_ = idle;
        lastTotal_ = total;
    }

    double load1 = 0.0, load5 = 0.0, load15 = 0.0;
    if (readLoadAvg(load1, load5, load15)) {
        loadLbl_->setText(tr("平均负载: %1 / %2 / %3")
                              .arg(load1, 0, 'f', 2)
                              .arg(load5, 0, 'f', 2)
                              .arg(load15, 0, 'f', 2));
    }

    double memUsedPct = 0.0;
    double memUsedBytes = 0.0;
    double memTotalBytes = 0.0;
    if (readMem(memUsedPct, memUsedBytes, memTotalBytes)) {
        memBar_->setValue(int(memUsedPct + 0.5));
        memLbl_->setText(tr("内存: %1% (已用 %2 / 总计 %3)")
                             .arg(memUsedPct, 0, 'f', 1)
                             .arg(formatBytes(memUsedBytes))
                             .arg(formatBytes(memTotalBytes)));
    }

    QHash<QString, QPair<quint64, quint64>> ifaceBytes;
    const bool netOk = readNet(ifaceBytes);
    if (netOk) {
        const double intervalSec = timer_.interval() / 1000.0;
        QHash<QString, QPair<double, double>> rates;
        double totalRxRate = 0.0;
        double totalTxRate = 0.0;
        for (auto it = ifaceBytes.constBegin(); it != ifaceBytes.constEnd(); ++it) {
            const QString& iface = it.key();
            const quint64 rx = it.value().first;
            const quint64 tx = it.value().second;
            const auto last = lastNetPerIface_.value(iface, qMakePair(rx, tx));
            const double rxDiff = double(rx - last.first);
            const double txDiff = double(tx - last.second);
            const double rxRate = intervalSec <= 0.0 ? 0.0 : rxDiff / intervalSec;
            const double txRate = intervalSec <= 0.0 ? 0.0 : txDiff / intervalSec;
            rates.insert(iface, qMakePair(qMax(0.0, rxRate), qMax(0.0, txRate)));
            totalRxRate += qMax(0.0, rxRate);
            totalTxRate += qMax(0.0, txRate);
        }
        lastNetPerIface_ = ifaceBytes;
        netInitialized_ = true;
        updateNetTable(rates, totalRxRate, totalTxRate);
        updateNetChart(totalRxRate, totalTxRate);
    } else {
        if (!netInitialized_) {
            netTable_->setRowCount(0);
        }
    }
}

void ResourcePanel::updateNetTable(const QHash<QString, QPair<double, double>>& rates, double totalRx, double totalTx) {
    // 生成排序后的网卡列表，保证界面稳定。
    auto interfaces = rates.keys();
    std::sort(interfaces.begin(), interfaces.end(), [](const QString& a, const QString& b) {
        return a.toLower() < b.toLower();
    });

    const int rowCount = interfaces.size() + 1; // include total row
    netTable_->setRowCount(rowCount);

    auto makeItem = [](const QString& text) {
        auto* item = new QTableWidgetItem(text);
        item->setTextAlignment(Qt::AlignCenter);
        return item;
    };

    const QString totalLabel = tr("总计");
    netTable_->setItem(0, 0, makeItem(totalLabel));
    netTable_->setItem(0, 1, makeItem(formatBytes(totalTx) + tr("/s")));
    netTable_->setItem(0, 2, makeItem(formatBytes(totalRx) + tr("/s")));
    netTable_->setItem(0, 3, makeItem(formatBytes(totalTx + totalRx) + tr("/s")));

    int row = 1;
    for (const auto& iface : interfaces) {
        const auto pair = rates.value(iface);
        const double rxRate = pair.first;
        const double txRate = pair.second;
        netTable_->setItem(row, 0, makeItem(iface));
        netTable_->setItem(row, 1, makeItem(formatBytes(txRate) + tr("/s")));
        netTable_->setItem(row, 2, makeItem(formatBytes(rxRate) + tr("/s")));
        netTable_->setItem(row, 3, makeItem(formatBytes(txRate + rxRate) + tr("/s")));
        ++row;
    }

    netTable_->resizeRowsToContents();
}

void ResourcePanel::updateNetChart(double rxRate, double txRate) {
    const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    if (chartStartMs_ == 0) {
        chartStartMs_ = nowMs;
    }
    const double t = (nowMs - chartStartMs_) / 1000.0;

    const double window = 60.0;
    // 记录最新数据点，并淘汰超出窗口的历史数据。
    netRxHistory_.append(QPointF(t, rxRate));
    netTxHistory_.append(QPointF(t, txRate));
    while (!netRxHistory_.isEmpty() && t - netRxHistory_.front().x() > window) {
        netRxHistory_.removeFirst();
    }
    while (!netTxHistory_.isEmpty() && t - netTxHistory_.front().x() > window) {
        netTxHistory_.removeFirst();
    }

    netRxSeries_->replace(netRxHistory_);
    netTxSeries_->replace(netTxHistory_);

    

    const double minX = qMax(0.0, t - window);
    const double maxX = qMax(window, t);
    // 确保 X 轴始终覆盖 [当前时间-窗口, 当前时间]。
    netAxisX_->setRange(minX, maxX);

    double maxRate = 0.0;
    for (const auto& point : netRxHistory_) {
        maxRate = qMax(maxRate, point.y());
    }
    for (const auto& point : netTxHistory_) {
        maxRate = qMax(maxRate, point.y());
    }
    if (maxRate < 1.0) {
        maxRate = 1.0;
    }
    // 给 Y 轴留 20% 裕度，避免曲线贴边。
    netAxisY_->setRange(0.0, maxRate * 1.2);
}

// 使用 gsettings 预设 GNOME 资源监视器窗口大小后启动外部程序。
void ResourcePanel::openSystemMonitor() {
    const QString gnomeMonitor = "gnome-system-monitor";
    const QString pathGnome = QStandardPaths::findExecutable(gnomeMonitor);
    if (!pathGnome.isEmpty()) {
        const QString gsettings = QStandardPaths::findExecutable("gsettings");
        if (!gsettings.isEmpty()) {
            QProcess::execute(gsettings, {"set", "org.gnome.gnome-system-monitor", "window-width", "1200"});
            QProcess::execute(gsettings, {"set", "org.gnome.gnome-system-monitor", "window-height", "800"});
            QProcess::execute(gsettings, {"set", "org.gnome.gnome-system-monitor", "maximized", "true"});
        }
        const QString cmd = QStringLiteral("LANG=zh_CN.UTF-8 LANGUAGE=zh_CN %1 --show-resources").arg(gnomeMonitor);
        if (QProcess::startDetached("bash", {"-lc", cmd})) {
            return;
        }
    }

    QMessageBox::warning(this, tr("未找到监视器"),
                         tr("未检测到 GNOME System Monitor，可通过 'sudo apt install gnome-system-monitor' 安装后再试。"));
}
