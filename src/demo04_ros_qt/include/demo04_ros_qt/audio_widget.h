#ifndef AUDIO_WIDGET_H
#define AUDIO_WIDGET_H

#include <QWidget>
//#include <audio.h>
//#include <speech.h>
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui { class Audio_Widget; }
QT_END_NAMESPACE

class Audio_Widget : public QWidget
{
    Q_OBJECT

public:
    Audio_Widget(QWidget *parent = nullptr);
    ~Audio_Widget();

    QString text;

    QString str;

signals:
    void robot_start(QString);

public slots:
    void on_pushButton_pressed();

    void on_pushButton_released();

    void on_btn_clear_clicked();

private:
    Ui::Audio_Widget *ui;
//    Audio *audio;
};
#endif // AUDIO_WIDGET_H
