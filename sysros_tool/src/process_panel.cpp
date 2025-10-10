#include "process_panel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QLineEdit>
#include <QMessageBox>
#include <QProcessEnvironment>
#include <algorithm>

// 将 ps 输出按行拆分，并去掉表头。
static QStringList parsePsOutput(const QString& txt) {
    QStringList lines = txt.split('\n', QString::SkipEmptyParts);
    if (!lines.isEmpty()) lines.removeFirst(); // header
    return lines;
}

ProcessPanel::ProcessPanel(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    auto* btns = new QHBoxLayout();

    // --- 顶部操作按钮 ----------------------------------------------------------
    refreshBtn_ = new QPushButton(tr("刷新"), this);
    killBtn_ = new QPushButton(tr("结束进程"), this);
    btns->addWidget(refreshBtn_);
    btns->addWidget(killBtn_);
    btns->addStretch();

    // --- 进程表格 --------------------------------------------------------------
    table_ = new QTableWidget(this);
    table_->setColumnCount(4);
    table_->setHorizontalHeaderLabels({tr("PID"), tr("用户"), tr("CPU%"), tr("命令")});
    table_->horizontalHeader()->setStretchLastSection(true);

    // --- 底部命令执行栏 --------------------------------------------------------
    auto* runBar = new QHBoxLayout();
    cmdEdit_ = new QLineEdit(this);
    runBtn_ = new QPushButton(tr("运行"), this);
    runBar->addWidget(cmdEdit_);
    runBar->addWidget(runBtn_);

    layout->addLayout(btns);
    layout->addWidget(table_);
    layout->addLayout(runBar);

    connect(refreshBtn_, &QPushButton::clicked, this, &ProcessPanel::refresh);
    connect(killBtn_, &QPushButton::clicked, this, &ProcessPanel::killSelected);
    connect(runBtn_, &QPushButton::clicked, this, &ProcessPanel::runCommand);

    refresh();
}

void ProcessPanel::refresh() {
    QProcess p;
    // ps 命令结果按命令名排序，限制前 200 行避免 UI 卡顿。
    p.start("bash", {"-lc", "ps -eo pid,user,pcpu,comm --sort=comm | head -n 200"});
    p.waitForFinished(5000);
    QString out = p.readAllStandardOutput();
    auto lines = parsePsOutput(out);
    struct ProcRow {
        QString pid;
        QString user;
        QString cpu;
        QString cmd;
    };

    QString currentUser = qEnvironmentVariable("USER");
    if (currentUser.isEmpty()) {
        currentUser = qEnvironmentVariable("LOGNAME");
    }

    QList<ProcRow> ownRows;
    QList<ProcRow> otherRows;

    for (const QString& line : lines) {
        auto parts = line.simplified().split(' ');
        if (parts.size() < 4) continue;
        ProcRow row{parts[0], parts[1], parts[2], parts.mid(3).join(' ')};
        if (!currentUser.isEmpty() && row.user == currentUser) {
            ownRows.append(row);
        } else {
            otherRows.append(row);
        }
    }

    auto sorter = [](const ProcRow& a, const ProcRow& b) {
        int cmp = QString::compare(a.cmd, b.cmd, Qt::CaseInsensitive);
        if (cmp == 0) {
            return a.pid.toLongLong() < b.pid.toLongLong();
        }
        return cmp < 0;
    };

    std::sort(ownRows.begin(), ownRows.end(), sorter);
    std::sort(otherRows.begin(), otherRows.end(), sorter);

    QList<ProcRow> orderedRows = ownRows;
    orderedRows.append(otherRows);

    table_->setRowCount(orderedRows.size());
    int r = 0;
    for (const auto& row : orderedRows) {
        table_->setItem(r, 0, new QTableWidgetItem(row.pid));
        table_->setItem(r, 1, new QTableWidgetItem(row.user));
        table_->setItem(r, 2, new QTableWidgetItem(row.cpu));
        table_->setItem(r, 3, new QTableWidgetItem(row.cmd));
        ++r;
    }
}

void ProcessPanel::killSelected() {
    auto items = table_->selectedItems();
    if (items.isEmpty()) return;
    bool ok = false;
    int pid = items.first()->text().toInt(&ok);
    if (!ok) return;
    // 直接 kill -9 可能风险较大，后续可改为先尝试 SIGTERM。
    QProcess::execute("bash", {"-lc", QString("kill -9 %1").arg(pid)});
    refresh();
}

void ProcessPanel::runCommand() {
    auto cmd = cmdEdit_->text().trimmed();
    if (cmd.isEmpty()) return;
    QProcess* p = new QProcess(this);
    p->setProgram("bash");
    p->setArguments({"-lc", cmd});
    p->setProcessChannelMode(QProcess::MergedChannels);
    // 由 Qt 负责子进程生命周期，退出后自动 deleteLater。
    connect(p, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), p, &QObject::deleteLater);
    p->start();
}
