#ifndef LOGHELPER_H
#define LOGHELPER_H

#include <QString>
#include <QDateTime>
#include "systemlogsdao.h"

// 全局日志记录工具类（单例模式）
class LogHelper
{
public:
    // 获取单例
    static LogHelper* getInstance();
    
    // 记录系统日志
    static void logSystem(const QString &content);
    
    // 记录操作日志（带用户）
    static void logOperation(const QString &content, int userId = 0, int deviceId = 0);
    
    // 记录告警日志
    static void logAlarm(const QString &content, int deviceId = 0);
    
    // 记录异常日志
    static void logException(const QString &content, int deviceId = 0);
    
    // 记录通用日志
    static void log(const QString &logType, const QString &content, int userId = 0, int deviceId = 0);
    
private:
    LogHelper();
    ~LogHelper();
    
    static LogHelper* instance;
    SystemLogsDao* logsDao;
};

#endif // LOGHELPER_H







