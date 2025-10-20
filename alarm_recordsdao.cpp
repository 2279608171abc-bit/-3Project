#include "alarm_recordsdao.h"

AlarmRecordsDao::AlarmRecordsDao(QObject *parent) : QObject(parent)
{
    userdatamenu = new UserDataMenu();
}

AlarmRecordsDao::~AlarmRecordsDao()
{
    delete userdatamenu;
    if (database.isOpen()) {
        database.close();
    }
}

// 打开数据库
bool AlarmRecordsDao::openDatabase()
{
    database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        qDebug() << "AlarmRecordsDao: 数据库连接失败！";
        return false;
    }
    
    qDebug() << "AlarmRecordsDao: 数据库连接成功";
    return true;
}

// 添加告警记录
bool AlarmRecordsDao::addRecord(int deviceId, const QString &timestamp, int status, const QString &content, const QString &note)
{
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("INSERT INTO alarm_records (device_id, timestamp, status, content, note) "
                 "VALUES (:device_id, :timestamp, :status, :content, :note)");
    query.bindValue(":device_id", deviceId);
    query.bindValue(":timestamp", timestamp);
    query.bindValue(":status", status);
    query.bindValue(":content", content);
    query.bindValue(":note", note);
    
    if (!query.exec()) {
        qDebug() << "添加告警记录失败：" << query.lastError().text();
        return false;
    }
    
    qDebug() << "成功添加告警记录";
    return true;
}

// 更新告警记录状态
bool AlarmRecordsDao::updateRecordStatus(int alarmId, int status, const QString &note, 
                                        const QString &/*handledBy*/, const QString &handledTime)
{
    // 注：handledBy 参数保留用于接口兼容性，但当前未使用
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("UPDATE alarm_records SET status = :status, note = :note, "
                 "handled_time = :handled_time WHERE alarm_id = :alarm_id");
    query.bindValue(":status", status);
    query.bindValue(":note", note);
    query.bindValue(":handled_time", handledTime);
    query.bindValue(":alarm_id", alarmId);
    
    if (!query.exec()) {
        qDebug() << "更新告警记录失败：" << query.lastError().text();
        return false;
    }
    
    qDebug() << "成功更新告警记录 ID:" << alarmId << "处理时间:" << handledTime;
    return true;
}

// 删除告警记录
bool AlarmRecordsDao::deleteRecord(int alarmId)
{
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("DELETE FROM alarm_records WHERE alarm_id = :alarm_id");
    query.bindValue(":alarm_id", alarmId);
    
    if (!query.exec()) {
        qDebug() << "删除告警记录失败：" << query.lastError().text();
        return false;
    }
    
    qDebug() << "成功删除告警记录 ID:" << alarmId;
    return true;
}

// 查询所有记录
QList<QVariantMap> AlarmRecordsDao::queryAllRecords()
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    if (!query.exec("SELECT * FROM alarm_records ORDER BY timestamp DESC, alarm_id DESC")) {
        qDebug() << "查询告警记录失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["alarm_id"] = query.value("alarm_id");
        map["device_id"] = query.value("device_id");
        map["timestamp"] = query.value("timestamp");
        map["status"] = query.value("status");
        map["content"] = query.value("content");
        map["note"] = query.value("note");
        map["handled_time"] = query.value("handled_time");  // 添加处理时间
        resultList.append(map);
    }
    
    qDebug() << "查询到" << resultList.size() << "条告警记录";
    return resultList;
}

// 根据设备ID查询记录
QList<QVariantMap> AlarmRecordsDao::queryRecordsByDevice(int deviceId)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("SELECT * FROM alarm_records WHERE device_id = :device_id ORDER BY timestamp DESC");
    query.bindValue(":device_id", deviceId);
    
    if (!query.exec()) {
        qDebug() << "查询设备告警记录失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["alarm_id"] = query.value("alarm_id");
        map["device_id"] = query.value("device_id");
        map["timestamp"] = query.value("timestamp");
        map["status"] = query.value("status");
        map["content"] = query.value("content");
        map["note"] = query.value("note");
        map["handled_time"] = query.value("handled_time");  // 添加处理时间
        resultList.append(map);
    }
    
    return resultList;
}

// 根据状态查询记录
QList<QVariantMap> AlarmRecordsDao::queryRecordsByStatus(int status)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("SELECT * FROM alarm_records WHERE status = :status ORDER BY timestamp DESC");
    query.bindValue(":status", status);
    
    if (!query.exec()) {
        qDebug() << "查询状态告警记录失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["alarm_id"] = query.value("alarm_id");
        map["device_id"] = query.value("device_id");
        map["timestamp"] = query.value("timestamp");
        map["status"] = query.value("status");
        map["content"] = query.value("content");
        map["note"] = query.value("note");
        map["handled_time"] = query.value("handled_time");  // 添加处理时间
        resultList.append(map);
    }
    
    return resultList;
}

// 根据时间范围查询记录
QList<QVariantMap> AlarmRecordsDao::queryRecordsByDateRange(const QString &startDate, const QString &endDate)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("SELECT * FROM alarm_records WHERE timestamp BETWEEN :start AND :end ORDER BY timestamp DESC");
    query.bindValue(":start", startDate);
    query.bindValue(":end", endDate);
    
    if (!query.exec()) {
        qDebug() << "查询时间范围告警记录失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["alarm_id"] = query.value("alarm_id");
        map["device_id"] = query.value("device_id");
        map["timestamp"] = query.value("timestamp");
        map["status"] = query.value("status");
        map["content"] = query.value("content");
        map["note"] = query.value("note");
        map["handled_time"] = query.value("handled_time");  // 添加处理时间
        resultList.append(map);
    }
    
    return resultList;
}

// 综合查询（设备、状态、时间范围）
QList<QVariantMap> AlarmRecordsDao::queryRecords(int deviceId, int status, const QString &startDate, const QString &endDate)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    // 构建动态SQL
    QString sql = "SELECT * FROM alarm_records WHERE 1=1";
    
    if (deviceId > 0) {
        sql += " AND device_id = :device_id";
    }
    if (status >= 0) {
        sql += " AND status = :status";
    }
    if (!startDate.isEmpty() && !endDate.isEmpty()) {
        sql += " AND timestamp BETWEEN :start AND :end";
    }
    sql += " ORDER BY timestamp DESC";
    
    QSqlQuery query(database);
    query.prepare(sql);
    
    if (deviceId > 0) {
        query.bindValue(":device_id", deviceId);
    }
    if (status >= 0) {
        query.bindValue(":status", status);
    }
    if (!startDate.isEmpty() && !endDate.isEmpty()) {
        query.bindValue(":start", startDate);
        query.bindValue(":end", endDate);
    }
    
    if (!query.exec()) {
        qDebug() << "综合查询告警记录失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["alarm_id"] = query.value("alarm_id");
        map["device_id"] = query.value("device_id");
        map["timestamp"] = query.value("timestamp");
        map["status"] = query.value("status");
        map["content"] = query.value("content");
        map["note"] = query.value("note");
        map["handled_time"] = query.value("handled_time");  // 添加处理时间
        resultList.append(map);
    }
    
    qDebug() << "综合查询到" << resultList.size() << "条告警记录";
    return resultList;
}

// 获取数据库连接
QSqlDatabase AlarmRecordsDao::getDatabase()
{
    return database;
}
