#include "systemlogsdao.h"

SystemLogsDao::SystemLogsDao(QObject *parent) : QObject(parent)
{
    userdatamenu = new UserDataMenu();
}

SystemLogsDao::~SystemLogsDao()
{
    delete userdatamenu;
    if (database.isOpen()) {
        database.close();
    }
}

// 打开数据库
bool SystemLogsDao::openDatabase()
{
    database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        qDebug() << "SystemLogsDao: 数据库连接失败！";
        return false;
    }
    
    qDebug() << "SystemLogsDao: 数据库连接成功";
    return true;
}

// 添加日志
bool SystemLogsDao::addLog(const QString &timestamp, const QString &logType, const QString &content, 
                           int userId, int deviceId)
{
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("INSERT INTO system_logs (timestamp, log_type, content, user_id, device_id) "
                 "VALUES (:timestamp, :log_type, :content, :user_id, :device_id)");
    query.bindValue(":timestamp", timestamp);
    query.bindValue(":log_type", logType);
    query.bindValue(":content", content);
    query.bindValue(":user_id", userId > 0 ? userId : QVariant());
    query.bindValue(":device_id", deviceId > 0 ? deviceId : QVariant());
    
    if (!query.exec()) {
        qDebug() << "添加日志失败：" << query.lastError().text();
        return false;
    }
    
    return true;
}

// 查询所有日志
QList<QVariantMap> SystemLogsDao::queryAllLogs()
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    if (!query.exec("SELECT * FROM system_logs ORDER BY timestamp DESC, log_id DESC")) {
        qDebug() << "查询日志失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["log_id"] = query.value("log_id");
        map["timestamp"] = query.value("timestamp");
        map["log_type"] = query.value("log_type");
        map["content"] = query.value("content");
        map["user_id"] = query.value("user_id");
        map["device_id"] = query.value("device_id");
        resultList.append(map);
    }
    
    qDebug() << "查询到" << resultList.size() << "条日志";
    return resultList;
}

// 按日志类型查询
QList<QVariantMap> SystemLogsDao::queryLogsByType(const QString &logType)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("SELECT * FROM system_logs WHERE log_type = :log_type ORDER BY timestamp DESC");
    query.bindValue(":log_type", logType);
    
    if (!query.exec()) {
        qDebug() << "按类型查询日志失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["log_id"] = query.value("log_id");
        map["timestamp"] = query.value("timestamp");
        map["log_type"] = query.value("log_type");
        map["content"] = query.value("content");
        map["user_id"] = query.value("user_id");
        map["device_id"] = query.value("device_id");
        resultList.append(map);
    }
    
    return resultList;
}

// 按时间范围查询
QList<QVariantMap> SystemLogsDao::queryLogsByDateRange(const QString &startDate, const QString &endDate)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("SELECT * FROM system_logs WHERE timestamp BETWEEN :start AND :end ORDER BY timestamp DESC");
    query.bindValue(":start", startDate);
    query.bindValue(":end", endDate);
    
    if (!query.exec()) {
        qDebug() << "按时间查询日志失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["log_id"] = query.value("log_id");
        map["timestamp"] = query.value("timestamp");
        map["log_type"] = query.value("log_type");
        map["content"] = query.value("content");
        map["user_id"] = query.value("user_id");
        map["device_id"] = query.value("device_id");
        resultList.append(map);
    }
    
    return resultList;
}

// 按关键词查询
QList<QVariantMap> SystemLogsDao::queryLogsByKeyword(const QString &keyword)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("SELECT * FROM system_logs WHERE content LIKE :keyword ORDER BY timestamp DESC");
    query.bindValue(":keyword", "%" + keyword + "%");
    
    if (!query.exec()) {
        qDebug() << "按关键词查询日志失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["log_id"] = query.value("log_id");
        map["timestamp"] = query.value("timestamp");
        map["log_type"] = query.value("log_type");
        map["content"] = query.value("content");
        map["user_id"] = query.value("user_id");
        map["device_id"] = query.value("device_id");
        resultList.append(map);
    }
    
    return resultList;
}

// 综合查询
QList<QVariantMap> SystemLogsDao::queryLogs(const QString &logType, const QString &startDate, 
                                            const QString &endDate, const QString &keyword)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    // 构建动态SQL
    QString sql = "SELECT * FROM system_logs WHERE 1=1";
    
    if (!logType.isEmpty() && logType != "all") {
        sql += " AND log_type = :log_type";
    }
    if (!startDate.isEmpty() && !endDate.isEmpty()) {
        sql += " AND timestamp BETWEEN :start AND :end";
    }
    if (!keyword.isEmpty()) {
        sql += " AND content LIKE :keyword";
    }
    sql += " ORDER BY timestamp DESC, log_id DESC";
    
    QSqlQuery query(database);
    query.prepare(sql);
    
    if (!logType.isEmpty() && logType != "all") {
        query.bindValue(":log_type", logType);
    }
    if (!startDate.isEmpty() && !endDate.isEmpty()) {
        query.bindValue(":start", startDate);
        query.bindValue(":end", endDate);
    }
    if (!keyword.isEmpty()) {
        query.bindValue(":keyword", "%" + keyword + "%");
    }
    
    if (!query.exec()) {
        qDebug() << "综合查询日志失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["log_id"] = query.value("log_id");
        map["timestamp"] = query.value("timestamp");
        map["log_type"] = query.value("log_type");
        map["content"] = query.value("content");
        map["user_id"] = query.value("user_id");
        map["device_id"] = query.value("device_id");
        resultList.append(map);
    }
    
    qDebug() << "综合查询到" << resultList.size() << "条日志";
    return resultList;
}

// 删除日志
bool SystemLogsDao::deleteLog(int logId)
{
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("DELETE FROM system_logs WHERE log_id = :log_id");
    query.bindValue(":log_id", logId);
    
    if (!query.exec()) {
        qDebug() << "删除日志失败：" << query.lastError().text();
        return false;
    }
    
    return true;
}

// 清空所有日志
bool SystemLogsDao::clearAllLogs()
{
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    if (!query.exec("DELETE FROM system_logs")) {
        qDebug() << "清空日志失败：" << query.lastError().text();
        return false;
    }
    
    qDebug() << "所有日志已清空";
    return true;
}

// 获取日志统计
QVariantMap SystemLogsDao::getLogStatistics()
{
    QVariantMap stats;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return stats;
        }
    }
    
    QSqlQuery query(database);
    
    // 统计总数
    query.exec("SELECT COUNT(*) as total FROM system_logs");
    if(query.next()){
        stats["total"] = query.value("total").toInt();
    }
    
    // 统计各类型数量
    query.exec("SELECT COUNT(*) as count FROM system_logs WHERE log_type = 'system'");
    if(query.next()){
        stats["system"] = query.value("count").toInt();
    }
    
    query.exec("SELECT COUNT(*) as count FROM system_logs WHERE log_type = 'operation'");
    if(query.next()){
        stats["operation"] = query.value("count").toInt();
    }
    
    query.exec("SELECT COUNT(*) as count FROM system_logs WHERE log_type = 'alarm'");
    if(query.next()){
        stats["alarm"] = query.value("count").toInt();
    }
    
    query.exec("SELECT COUNT(*) as count FROM system_logs WHERE log_type = 'exception'");
    if(query.next()){
        stats["exception"] = query.value("count").toInt();
    }
    
    return stats;
}

// 获取数据库连接
QSqlDatabase SystemLogsDao::getDatabase()
{
    return database;
}







