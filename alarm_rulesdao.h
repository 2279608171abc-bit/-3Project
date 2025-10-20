#ifndef ALARM_RULESDAO_H
#define ALARM_RULESDAO_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QVariantList>
#include "userdatamenu.h"

class AlarmRulesDao : public QObject
{

public:
    explicit AlarmRulesDao(QObject *parent = nullptr);
    ~AlarmRulesDao();
    
    // 打开数据库
    bool openDatabase();
    
    // 添加告警规则
    bool addRule(int deviceId, const QString &description, const QString &condition, const QString &action);
    
    // 更新告警规则
    bool updateRule(int ruleId, int deviceId, const QString &description, const QString &condition, const QString &action);
    
    // 删除告警规则
    bool deleteRule(int ruleId);
    
    // 查询所有规则
    QList<QVariantMap> queryAllRules();
    
    // 根据设备ID查询规则
    QList<QVariantMap> queryRulesByDevice(int deviceId);
    
    // 获取数据库连接
    QSqlDatabase getDatabase();
    
private:
    UserDataMenu *userdatamenu;
    QSqlDatabase database;
};

#endif // ALARM_RULESDAO_H
