#include "../include/demo04_ros_qt/speech.h"
#include "../include/demo04_ros_qt/http.h"

Speech::Speech(QObject *parent) : QObject(parent)
{

}

QString Speech::speechIdentify(QString fileName)
{
    QString accessToken;
    //获取access_token
    QString TokenUrl = QString(baiduTokenUrl).arg(client_id).arg(client_sercet);

    QMap<QString,QString> header;
    header.insert(QString("Content-Type"),QString("audio/pcm;rate=16000"));

    QByteArray requestData; //发送的内容
    QByteArray replyData; //服务器返回的内容

    Http m_http;
    bool result = m_http.post_sync(TokenUrl,header,requestData,replyData);
    if(result)
    {
        QString key = "access_token";
        accessToken = getJsonValue(replyData,key);
//        qDebug()<<accessToken;
    }
    else
    {
//        this->close();
    }

    //识别语音
    QString speechUrl = QString(baiduSpeechUrl).arg(QHostInfo::localHostName()).arg(accessToken);
    //打开文件，并将文件转换成QByteArray
    QFile file;
    file.setFileName(fileName);
    file.open(QIODevice::ReadOnly);
    requestData = file.readAll();
    file.close();
    //再次发起请求
    replyData.clear();
    bool result1 = m_http.post_sync(speechUrl,header,requestData,replyData);
    if(result1)
    {
        QString key = "result";
        QString text = getJsonValue(replyData,key);
//        qDebug()<<accessToken;
        return text;
    }
    else
    {
        QMessageBox::warning(nullptr,"识别提示","识别失败");
    }
    return " ";
}

QString Speech::getJsonValue(QByteArray ba, QString key)
{
    QJsonParseError parseError;
    QJsonDocument jsonDocument = QJsonDocument::fromJson(ba,&parseError);
    if(parseError.error == QJsonParseError::NoError)
    {
        if(jsonDocument.isObject())
        {
            //jsonDoceument转换成json对象
            QJsonObject jsonObj = jsonDocument.object();
            if(jsonObj.contains(key))
            {
                QJsonValue jsonValue = jsonObj.value(key);
                if(jsonValue.isString()) //字符串
                {
                    return jsonValue.toString();
                }
                else if(jsonValue.isArray()) //数组
                {
                    QJsonArray arr = jsonValue.toArray(); //转换成jsonArray
                    QJsonValue jv = arr.at(0); //获取第一个元素
                    return jv.toString();
                }
            }
        }
    }

    return " ";
}
