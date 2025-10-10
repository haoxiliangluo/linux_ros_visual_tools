#include "linux_ros_visual_tools_suite/serial_panel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

SerialPanel::SerialPanel(QWidget* parent)
    : ModuleBase(tr("串口工具"), parent) {
    auto* v = qobject_cast<QVBoxLayout*>(layout());

    auto* row1 = new QHBoxLayout();
    portBox_ = new QComboBox(this);
    baudBox_ = new QComboBox(this);
    baudBox_->addItems({"9600","19200","38400","57600","115200"});
    refreshBtn_ = new QPushButton(tr("刷新"), this);
    openBtn_ = new QPushButton(tr("打开"), this);
    closeBtn_ = new QPushButton(tr("关闭"), this);
    row1->addWidget(portBox_);
    row1->addWidget(baudBox_);
    row1->addWidget(refreshBtn_);
    row1->addWidget(openBtn_);
    row1->addWidget(closeBtn_);

    rxBox_ = new QTextEdit(this);
    rxBox_->setReadOnly(true);

    auto* row2 = new QHBoxLayout();
    txEdit_ = new QLineEdit(this);
    sendBtn_ = new QPushButton(tr("发送"), this);
    row2->addWidget(txEdit_);
    row2->addWidget(sendBtn_);

    v->addLayout(row1);
    v->addWidget(rxBox_);
    v->addLayout(row2);

    connect(refreshBtn_, &QPushButton::clicked, this, &SerialPanel::refreshPorts);
    connect(openBtn_, &QPushButton::clicked, this, &SerialPanel::openPort);
    connect(closeBtn_, &QPushButton::clicked, this, &SerialPanel::closePort);
    connect(sendBtn_, &QPushButton::clicked, this, &SerialPanel::sendData);

    connect(&serial_, &QSerialPort::readyRead, this, &SerialPanel::onReadyRead);
    connect(&serial_, &QSerialPort::errorOccurred, this, &SerialPanel::handleError);
    connect(portBox_, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int){ updateUiState(); });

    refreshPorts();
}

void SerialPanel::refreshPorts(){
    portBox_->clear();
    const auto ports = QSerialPortInfo::availablePorts();
    for (const auto& info : ports) {
        const auto label = info.description().isEmpty()
                               ? info.portName()
                               : QStringLiteral("%1 (%2)").arg(info.portName(), info.description());
        portBox_->addItem(label, info.portName());
    }
    if (portBox_->count() == 0) {
        setStatus(tr("未检测到串口"));
    } else {
        setStatus(tr("请选择串口"));
    }
    updateUiState();
}

void SerialPanel::openPort(){
    if (serial_.isOpen()) return;
    if (portBox_->count() == 0 || portBox_->currentIndex() < 0) {
        setStatus(tr("无可用串口"));
        return;
    }
    serial_.close();
    const auto portIdentifier = portBox_->currentData().toString();
    serial_.setPortName(portIdentifier.isEmpty() ? portBox_->currentText() : portIdentifier);
    serial_.setBaudRate(baudBox_->currentText().toInt());
    serial_.setDataBits(QSerialPort::Data8);
    serial_.setParity(QSerialPort::NoParity);
    serial_.setStopBits(QSerialPort::OneStop);
    serial_.setFlowControl(QSerialPort::NoFlowControl);
    if (!serial_.open(QIODevice::ReadWrite)) {
        setStatus(tr("打开失败: %1").arg(serial_.errorString()));
    } else {
        setStatus(tr("已打开 %1").arg(portBox_->currentText()));
    }
    updateUiState();
}

void SerialPanel::closePort(){
    if (serial_.isOpen()) serial_.close();
    setStatus(tr("已关闭"));
    updateUiState();
}

void SerialPanel::sendData(){
    if (!serial_.isOpen()) return;
    auto data = txEdit_->text().toUtf8();
    serial_.write(data);
}

void SerialPanel::onReadyRead(){
    auto data = serial_.readAll();
    rxBox_->append(QString::fromUtf8(data));
}

void SerialPanel::stop(){
    closePort();
}

void SerialPanel::handleError(QSerialPort::SerialPortError error) {
    if (error == QSerialPort::NoError || error == QSerialPort::TimeoutError) {
        return;
    }
    setStatus(tr("串口错误: %1").arg(serial_.errorString()));
    if (serial_.isOpen()) {
        serial_.close();
    }
    updateUiState();
}

void SerialPanel::updateUiState() {
    const bool hasPorts = portBox_->count() > 0;
    const bool isOpen = serial_.isOpen();
    openBtn_->setEnabled(hasPorts && !isOpen);
    closeBtn_->setEnabled(isOpen);
    sendBtn_->setEnabled(isOpen);
}
