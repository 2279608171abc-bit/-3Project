#ifndef SERIALSIMULATORDATA_H
#define SERIALSIMULATORDATA_H
#include <QSerialPort>
#include <QWidget>
#include <QSerialPortInfo>
#include <QDebug>
#include <QMessageBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include "datadao.h"
#include "loghelper.h"
#include "alarmengine.h"

namespace Ui {
class serialSimulatorData;
}

class serialSimulatorData : public QWidget
{
    Q_OBJECT

public:
    explicit serialSimulatorData(QWidget *parent = nullptr);
    ~serialSimulatorData();

private slots:
    void on_pushButton_opendata_clicked();
    void on_pushButton_senddata_clicked();
    void onSerialDataReceived();  // 串口数据接收槽函数

private:
    Ui::serialSimulatorData *ui;
    QSerialPort *serialport;
    DataDao *dataDao;
    AlarmEngine *alarmEngine;  // 告警检测引擎
    int currentDataId;  // 当前要更新的data_id (1-8循环)
    
    // 解析接收到的数据
    void parseAndSaveData(const QString &data);
};

#endif // SERIALSIMULATORDATA_H
