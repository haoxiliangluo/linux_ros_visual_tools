#include "linux_ros_visual_tools_suite/process_pane.h"

#include <QtGlobal>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>

ProcessPane::ProcessPane(const QString& title, const QString& command, QWidget* parent)
	: QWidget(parent), title_(title), command_(command) {
	auto* mainLayout = new QVBoxLayout(this);
	auto* controlsLayout = new QHBoxLayout();

	startBtn_ = new QPushButton(tr("启动"), this);
	stopBtn_ = new QPushButton(tr("停止"), this);
	statusLabel_ = new QLabel(tr("状态: 未运行"), this);

	controlsLayout->addWidget(startBtn_);
	controlsLayout->addWidget(stopBtn_);
	controlsLayout->addWidget(statusLabel_);
	controlsLayout->addStretch();

	output_ = new QTextEdit(this);
	output_->setReadOnly(true);

	mainLayout->addLayout(controlsLayout);
	mainLayout->addWidget(new QLabel(title_, this));
	mainLayout->addWidget(output_);

	connect(startBtn_, &QPushButton::clicked, this, &ProcessPane::startProcess);
	connect(stopBtn_, &QPushButton::clicked, this, &ProcessPane::stopProcess);
	connect(&process_, &QProcess::readyReadStandardOutput, this, &ProcessPane::handleReadyRead);
	connect(&process_, &QProcess::readyReadStandardError, this, &ProcessPane::handleReadyRead);
	connect(&process_, &QProcess::stateChanged, this, &ProcessPane::handleStateChanged);
	connect(&process_, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &ProcessPane::handleFinished);

	updateUi();
}

void ProcessPane::startProcess() {
	if (process_.state() == QProcess::Running) {
		return;
	}

	process_.setProgram("bash");
	process_.setArguments({"-lc", command_});
	process_.setProcessChannelMode(QProcess::MergedChannels);
	appendLine(QStringLiteral("==== 启动 %1 ====").arg(title_));
	process_.start();
	updateUi();
}

void ProcessPane::stopProcess() {
	if (process_.state() == QProcess::NotRunning) {
		return;
	}
	appendLine(QStringLiteral("==== 停止 %1 ====").arg(title_));
	process_.kill();
	process_.waitForFinished(2000);
	updateUi();
}

void ProcessPane::handleReadyRead() {
	appendLine(QString::fromUtf8(process_.readAll()));
}

void ProcessPane::handleStateChanged(QProcess::ProcessState state) {
	QString text;
	switch (state) {
	case QProcess::NotRunning:
		text = tr("状态: 未运行");
		break;
	case QProcess::Starting:
		text = tr("状态: 启动中");
		break;
	case QProcess::Running:
		text = tr("状态: 运行中");
		break;
	}
	statusLabel_->setText(text);
	updateUi();
}

void ProcessPane::handleFinished(int exitCode, QProcess::ExitStatus status) {
	if (status == QProcess::NormalExit) {
		appendLine(QStringLiteral("==== %1 退出，code=%2 ====").arg(title_).arg(exitCode));
	} else {
		appendLine(QStringLiteral("==== %1 异常退出 ====").arg(title_));
	}
	updateUi();
}

void ProcessPane::updateUi() {
	const bool running = process_.state() == QProcess::Running;
	startBtn_->setEnabled(!running);
	stopBtn_->setEnabled(running);
}

void ProcessPane::appendLine(const QString& text) {
	if (text.isEmpty()) {
		return;
	}
	output_->append(text.trimmed());
}
