#ifndef ALARM_RECORDSDAO_H
#define ALARM_RECORDSDAO_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QVariantList>
#include "userdatamenu.h"

class AlarmRecordsDao : public QObject
{

public:
    explicit AlarmRecordsDao(QObject *parent = nullptr);
    ~AlarmRecordsDao();
    
    // 打开数据库
    bool openDatabase();
    
    // 添加告警记录
    bool addRecord(int deviceId, const QString &timestamp, int status, const QString &content, const QString &note = "");
    
    // 更新告警记录状态
    bool updateRecordStatus(int alarmId, int status, const QString &note = "", 
                           const QString &handledBy = "", const QString &handledTime = "");
    
    // 删除告警记录
    bool deleteRecord(int alarmId);
    
    // 查询所有记录
    QList<QVariantMap> queryAllRecords();
    
    // 根据设备ID查询记录
    QList<QVariantMap> queryRecordsByDevice(int deviceId);
    
    // 根据状态查询记录
    QList<QVariantMap> queryRecordsByStatus(int status);
    
    // 根据时间范围查询记录
    QList<QVariantMap> queryRecordsByDateRange(const QString &startDate, const QString &endDate);
    
    // 综合查询（设备、状态、时间范围）
    QList<QVariantMap> queryRecords(int deviceId, int status, const QString &startDate, const QString &endDate);
    
    // 获取数据库连接
    QSqlDatabase getDatabase();
    
private:
    UserDataMenu *userdatamenu;
    QSqlDatabase database;
};

#endif // ALARM_RECORDSDAO_H
