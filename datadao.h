#ifndef DATADAO_H
#define DATADAO_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QVariantList>
#include "userdatamenu.h"

class DataDao : public QObject
{

public:
    explicit DataDao(QObject *parent = nullptr);
    ~DataDao();
    
    // 打开数据库
    bool openDatabase();
    
    // 更新数据（temperature, humid, light）
    bool updateSensorData(int dataId, double temperature, double humid, double light);
    
    // 查询指定日期范围的数据
    QList<QVariantMap> queryDataByDateRange(const QString &startDate, const QString &endDate);
    
    // 查询最近的N条数据
    QList<QVariantMap> queryRecentData(int limit = 10);
    
    // 根据data_id查询单个设备数据
    QVariantMap queryDataById(int dataId);
    
    // 获取数据库连接
    QSqlDatabase getDatabase();
    
private:
    UserDataMenu *userdatamenu;
    QSqlDatabase database;
};

#endif // DATADAO_H
