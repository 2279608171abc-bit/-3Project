#ifndef SYSTEMLOGSDAO_H
#define SYSTEMLOGSDAO_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QVariantList>
#include "userdatamenu.h"

class SystemLogsDao : public QObject
{
    Q_OBJECT
public:
    explicit SystemLogsDao(QObject *parent = nullptr);
    ~SystemLogsDao();
    
    // 打开数据库
    bool openDatabase();
    
    // 添加日志
    bool addLog(const QString &timestamp, const QString &logType, const QString &content, 
                int userId = 0, int deviceId = 0);
    
    // 查询所有日志
    QList<QVariantMap> queryAllLogs();
    
    // 按日志类型查询
    QList<QVariantMap> queryLogsByType(const QString &logType);
    
    // 按时间范围查询
    QList<QVariantMap> queryLogsByDateRange(const QString &startDate, const QString &endDate);
    
    // 按关键词查询
    QList<QVariantMap> queryLogsByKeyword(const QString &keyword);
    
    // 综合查询（类型 + 时间 + 关键词）
    QList<QVariantMap> queryLogs(const QString &logType, const QString &startDate, 
                                  const QString &endDate, const QString &keyword);
    
    // 删除日志
    bool deleteLog(int logId);
    
    // 清空所有日志
    bool clearAllLogs();
    
    // 获取日志统计
    QVariantMap getLogStatistics();
    
    // 获取数据库连接
    QSqlDatabase getDatabase();
    
private:
    UserDataMenu *userdatamenu;
    QSqlDatabase database;
};

#endif // SYSTEMLOGSDAO_H
