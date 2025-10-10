#pragma once
#include <QWidget>
#include <QTimer>
#include <QHash>
#include <QPair>
#include <QList>
#include <QPointF>
class QProgressBar;
class QLabel;
class QPushButton;
class QTableWidget;

namespace QtCharts {
class QChartView;
class QLineSeries;
class QValueAxis;
}

/**
 * @brief 资源监控页签，负责展现 CPU / 内存 / 网络等实时指标。
 *
 * 该类周期性读取 /proc 中的内核统计数据，并在界面上以进度条、表格
 * 和折线图的形式展示，还提供一键启动 GNOME 资源监视器的入口。
 */
class ResourcePanel : public QWidget {
    Q_OBJECT
public:
    explicit ResourcePanel(QWidget* parent = nullptr);
private slots:
    void tick();
    void openSystemMonitor();
private:
    QTimer timer_;
    QProgressBar* cpuBar_{};
    QProgressBar* memBar_{};
    QLabel* cpuLbl_{};
    QLabel* memLbl_{};
    QLabel* loadLbl_{};
    QTableWidget* netTable_{};
    QtCharts::QChartView* netChartView_{};
    QtCharts::QLineSeries* netTxSeries_{};
    QtCharts::QLineSeries* netRxSeries_{};
    QtCharts::QValueAxis* netAxisX_{};
    QtCharts::QValueAxis* netAxisY_{};
    QPushButton* openMonitorBtn_{};
    quint64 lastIdle_ = 0;
    quint64 lastTotal_ = 0;
    QHash<QString, QPair<quint64, quint64>> lastNetPerIface_;
    bool netInitialized_ = false;
    qint64 chartStartMs_ = 0;
    QList<QPointF> netRxHistory_;
    QList<QPointF> netTxHistory_;
    /// 将按网卡统计的上/下行速率填入表格第一列（总计）+ 各网卡行。
    void updateNetTable(const QHash<QString, QPair<double, double>>& rates, double totalRx, double totalTx);
    /// 更新折线图的历史数据，并保持 60s 的滑动窗口显示。
    void updateNetChart(double rxRate, double txRate);
};
