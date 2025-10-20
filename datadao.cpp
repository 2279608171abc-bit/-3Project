#include "datadao.h"

DataDao::DataDao(QObject *parent) : QObject(parent)
{
    userdatamenu = new UserDataMenu();
}

DataDao::~DataDao()
{
    delete userdatamenu;
    if (database.isOpen()) {
        database.close();
    }
}

// 打开数据库
bool DataDao::openDatabase()
{
    database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        qDebug() << "DataDao: 数据库连接失败！";
        return false;
    }
    
    qDebug() << "DataDao: 数据库连接成功";
    return true;
}

// 更新传感器数据
bool DataDao::updateSensorData(int dataId, double temperature, double humid, double light)
{
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("UPDATE data SET temperature = :temp, humid = :humid, light = :light WHERE data_id = :id");
    query.bindValue(":temp", temperature);
    query.bindValue(":humid", humid);
    query.bindValue(":light", light);
    query.bindValue(":id", dataId);
    
    if (!query.exec()) {
        qDebug() << "更新数据失败：" << query.lastError().text();
        return false;
    }
    
    qDebug() << "成功更新 data_id =" << dataId << "的数据";
    return true;
}

// 查询指定日期范围的数据
QList<QVariantMap> DataDao::queryDataByDateRange(const QString &startDate, const QString &endDate)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("SELECT * FROM data WHERE timestamp BETWEEN :start AND :end ORDER BY timestamp, data_id");
    query.bindValue(":start", startDate);
    query.bindValue(":end", endDate);
    
    if (!query.exec()) {
        qDebug() << "查询数据失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["data_id"] = query.value("data_id");
        map["device_id"] = query.value("device_id");
        map["timestamp"] = query.value("timestamp");
        map["temperature"] = query.value("temperature");
        map["humid"] = query.value("humid");
        map["light"] = query.value("light");
        resultList.append(map);
    }
    
    qDebug() << "查询到" << resultList.size() << "条数据";
    return resultList;
}

// 查询最近的N条数据
QList<QVariantMap> DataDao::queryRecentData(int limit)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    // 修改：只查询 data_id 为 1-4 的数据（这些是通过串口更新的数据）
    // 并且只查询有效数据（temperature IS NOT NULL）
    QString queryStr = QString("SELECT * FROM data WHERE data_id BETWEEN 1 AND %1 "
                              "AND temperature IS NOT NULL "
                              "ORDER BY data_id ASC").arg(limit);
    
    if (!query.exec(queryStr)) {
        qDebug() << "查询最近数据失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["data_id"] = query.value("data_id");
        map["device_id"] = query.value("device_id");
        map["timestamp"] = query.value("timestamp");
        map["temperature"] = query.value("temperature");
        map["humid"] = query.value("humid");
        map["light"] = query.value("light");
        resultList.append(map);
        
        // 调试输出
        qDebug() << "查询到数据: data_id=" << map["data_id"] 
                 << ", temp=" << map["temperature"] 
                 << ", humid=" << map["humid"]
                 << ", light=" << map["light"];
    }
    
    qDebug() << "共查询到" << resultList.size() << "条有效数据";
    return resultList;
}

// 根据data_id查询单个设备数据
QVariantMap DataDao::queryDataById(int dataId)
{
    QVariantMap result;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return result;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("SELECT * FROM data WHERE data_id = :id");
    query.bindValue(":id", dataId);
    
    if (!query.exec()) {
        qDebug() << "查询data_id=" << dataId << "的数据失败：" << query.lastError().text();
        return result;
    }
    
    if (query.next()) {
        result["data_id"] = query.value("data_id");
        result["device_id"] = query.value("device_id");
        result["timestamp"] = query.value("timestamp");
        result["temperature"] = query.value("temperature");
        result["humid"] = query.value("humid");
        result["light"] = query.value("light");
        
        qDebug() << "查询到设备" << dataId << "的数据: T=" << result["temperature"] 
                 << ", H=" << result["humid"] << ", L=" << result["light"];
    } else {
        qDebug() << "未找到data_id=" << dataId << "的数据";
    }
    
    return result;
}

// 获取数据库连接
QSqlDatabase DataDao::getDatabase()
{
    return database;
}
