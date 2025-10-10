#ifndef AUDIO_H
#define AUDIO_H

#include <QObject>
#include <QAudioFormat>
#include <QAudioDeviceInfo>
#include <QMessageBox>
#include <QAudioInput>
#include <QFile>

class Audio : public QObject
{
    Q_OBJECT
public:
    explicit Audio(QObject *parent = nullptr);

    //开始录音
    void start_Audio(QString fileName);
    //停止录音
    void stop_Audio();

signals:

private:
    QAudioInput *m_audio;
    QFile *m_file;
};

#endif // AUDIO_H
