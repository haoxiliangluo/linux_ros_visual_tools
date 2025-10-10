#pragma once
#include "module_base.h"
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QComboBox>
#include <QPushButton>
#include <QTextEdit>
#include <QLineEdit>

class SerialPanel : public ModuleBase {
    Q_OBJECT
public:
    explicit SerialPanel(QWidget* parent = nullptr);
    void stop() override;
private slots:
    void refreshPorts();
    void openPort();
    void closePort();
    void sendData();
    void onReadyRead();
    void handleError(QSerialPort::SerialPortError error);
private:
    void updateUiState();
    QSerialPort serial_;
    QComboBox* portBox_{};
    QComboBox* baudBox_{};
    QPushButton* refreshBtn_{};
    QPushButton* openBtn_{};
    QPushButton* closeBtn_{};
    QTextEdit* rxBox_{};
    QLineEdit* txEdit_{};
    QPushButton* sendBtn_{};
};
