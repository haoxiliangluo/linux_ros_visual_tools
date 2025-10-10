#pragma once
#include <QWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QLabel>

class ModuleBase : public QWidget {
    Q_OBJECT
public:
    explicit ModuleBase(const QString& name, QWidget* parent = nullptr)
        : QWidget(parent), name_(name) {
        auto* layout = new QVBoxLayout(this);
        statusLbl_ = new QLabel(tr("状态: 正常"), this);
        layout->addWidget(statusLbl_);
        setLayout(layout);
    }
    virtual void start() {}
    virtual void stop() {}
    virtual void restart() { stop(); start(); }
    QString name() const { return name_; }
    void setStatus(const QString& s) { statusLbl_->setText(tr("状态: %1").arg(s)); }
protected:
    QString name_;
    QLabel* statusLbl_;
};
