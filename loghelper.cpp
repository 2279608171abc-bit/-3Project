#include "loghelper.h"

LogHelper* LogHelper::instance = nullptr;

LogHelper::LogHelper()
{
    logsDao = new SystemLogsDao();
    logsDao->openDatabase();
}

LogHelper::~LogHelper()
{
    delete logsDao;
}

// 获取单例
LogHelper* LogHelper::getInstance()
{
    if(instance == nullptr){
        instance = new LogHelper();
    }
    return instance;
}

// 记录系统日志
void LogHelper::logSystem(const QString &content)
{
    getInstance()->logsDao->addLog(
        QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),
        "system",
        content,
        0,
        0
    );
}

// 记录操作日志
void LogHelper::logOperation(const QString &content, int userId, int deviceId)
{
    getInstance()->logsDao->addLog(
        QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),
        "operation",
        content,
        userId,
        deviceId
    );
}

// 记录告警日志
void LogHelper::logAlarm(const QString &content, int deviceId)
{
    getInstance()->logsDao->addLog(
        QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),
        "alarm",
        content,
        0,
        deviceId
    );
}

// 记录异常日志
void LogHelper::logException(const QString &content, int deviceId)
{
    getInstance()->logsDao->addLog(
        QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),
        "exception",
        content,
        0,
        deviceId
    );
}

// 记录通用日志
void LogHelper::log(const QString &logType, const QString &content, int userId, int deviceId)
{
    getInstance()->logsDao->addLog(
        QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),
        logType,
        content,
        userId,
        deviceId
    );
}







