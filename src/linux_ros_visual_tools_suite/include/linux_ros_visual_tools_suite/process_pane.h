#pragma once

#include <QWidget>
#include <QProcess>

class QPushButton;
class QLabel;
class QTextEdit;

class ProcessPane : public QWidget {
    Q_OBJECT
public:
    ProcessPane(const QString& title, const QString& command, QWidget* parent = nullptr);

private slots:
    void startProcess();
    void stopProcess();
    void handleReadyRead();
    void handleStateChanged(QProcess::ProcessState state);
    void handleFinished(int exitCode, QProcess::ExitStatus status);

private:
    void updateUi();
    void appendLine(const QString& text);

    QString title_;
    QString command_;
    QProcess process_;
    QPushButton* startBtn_{};
    QPushButton* stopBtn_{};
    QLabel* statusLabel_{};
    QTextEdit* output_{};
};
