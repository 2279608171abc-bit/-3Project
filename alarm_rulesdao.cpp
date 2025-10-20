#include "alarm_rulesdao.h"

AlarmRulesDao::AlarmRulesDao(QObject *parent) : QObject(parent)
{
    userdatamenu = new UserDataMenu();
}

AlarmRulesDao::~AlarmRulesDao()
{
    delete userdatamenu;
    if (database.isOpen()) {
        database.close();
    }
}

// 打开数据库
bool AlarmRulesDao::openDatabase()
{
    database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        qDebug() << "AlarmRulesDao: 数据库连接失败！";
        return false;
    }
    
    qDebug() << "AlarmRulesDao: 数据库连接成功";
    return true;
}

// 添加告警规则
bool AlarmRulesDao::addRule(int deviceId, const QString &description, const QString &condition, const QString &action)
{
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("INSERT INTO alarm_rules (device_id, description, condition, action) "
                 "VALUES (:device_id, :desc, :cond, :action)");
    query.bindValue(":device_id", deviceId);
    query.bindValue(":desc", description);
    query.bindValue(":cond", condition);
    query.bindValue(":action", action);
    
    if (!query.exec()) {
        qDebug() << "添加规则失败：" << query.lastError().text();
        return false;
    }
    
    qDebug() << "成功添加告警规则";
    return true;
}

// 更新告警规则
bool AlarmRulesDao::updateRule(int ruleId, int deviceId, const QString &description, const QString &condition, const QString &action)
{
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("UPDATE alarm_rules SET device_id = :device_id, description = :desc, "
                 "condition = :cond, action = :action WHERE rule_id = :rule_id");
    query.bindValue(":device_id", deviceId);
    query.bindValue(":desc", description);
    query.bindValue(":cond", condition);
    query.bindValue(":action", action);
    query.bindValue(":rule_id", ruleId);
    
    if (!query.exec()) {
        qDebug() << "更新规则失败：" << query.lastError().text();
        return false;
    }
    
    qDebug() << "成功更新规则 ID:" << ruleId;
    return true;
}

// 删除告警规则
bool AlarmRulesDao::deleteRule(int ruleId)
{
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return false;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("DELETE FROM alarm_rules WHERE rule_id = :rule_id");
    query.bindValue(":rule_id", ruleId);
    
    if (!query.exec()) {
        qDebug() << "删除规则失败：" << query.lastError().text();
        return false;
    }
    
    qDebug() << "成功删除规则 ID:" << ruleId;
    return true;
}

// 查询所有规则
QList<QVariantMap> AlarmRulesDao::queryAllRules()
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    if (!query.exec("SELECT * FROM alarm_rules ORDER BY rule_id")) {
        qDebug() << "查询规则失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["rule_id"] = query.value("rule_id");
        map["device_id"] = query.value("device_id");
        map["description"] = query.value("description");
        map["condition"] = query.value("condition");
        map["action"] = query.value("action");
        resultList.append(map);
    }
    
    qDebug() << "查询到" << resultList.size() << "条规则";
    return resultList;
}

// 根据设备ID查询规则
QList<QVariantMap> AlarmRulesDao::queryRulesByDevice(int deviceId)
{
    QList<QVariantMap> resultList;
    
    if (!database.isOpen()) {
        if (!openDatabase()) {
            return resultList;
        }
    }
    
    QSqlQuery query(database);
    query.prepare("SELECT * FROM alarm_rules WHERE device_id = :device_id ORDER BY rule_id");
    query.bindValue(":device_id", deviceId);
    
    if (!query.exec()) {
        qDebug() << "查询设备规则失败：" << query.lastError().text();
        return resultList;
    }
    
    while (query.next()) {
        QVariantMap map;
        map["rule_id"] = query.value("rule_id");
        map["device_id"] = query.value("device_id");
        map["description"] = query.value("description");
        map["condition"] = query.value("condition");
        map["action"] = query.value("action");
        resultList.append(map);
    }
    
    return resultList;
}

// 获取数据库连接
QSqlDatabase AlarmRulesDao::getDatabase()
{
    return database;
}
