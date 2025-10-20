#include "alarmengine.h"
#include <QDateTime>
#include <QRegularExpression>

AlarmEngine::AlarmEngine(QObject *parent) : QObject(parent)
{
    rulesDao = new AlarmRulesDao(this);
    recordsDao = new AlarmRecordsDao(this);
    
    // 打开数据库连接
    rulesDao->openDatabase();
    recordsDao->openDatabase();
    
    qDebug() << "告警检测引擎已初始化";
}

AlarmEngine::~AlarmEngine()
{
    delete rulesDao;
    delete recordsDao;
}

// 检测设备数据是否触发告警
int AlarmEngine::checkAlarms(int deviceId, double temperature, double humid, double light)
{
    qDebug() << "开始检测设备" << deviceId << "的告警规则...";
    qDebug() << "  当前数据: T=" << temperature << ", H=" << humid << ", L=" << light;
    
    // 获取该设备的所有告警规则
    QList<QVariantMap> rules = rulesDao->queryRulesByDevice(deviceId);
    
    if(rules.isEmpty()){
        qDebug() << "  设备" << deviceId << "没有配置告警规则";
        // 检查是否需要自动恢复告警
        autoResolveAlarms(deviceId);
        return 0;
    }
    
    int triggeredCount = 0;
    bool anyAlarmTriggered = false;
    
    // 检查每一条规则
    for(const QVariantMap &rule : rules){
        QString condition = rule["condition"].toString();
        QString description = rule["description"].toString();
        QString action = rule["action"].toString();
        
        // 评估条件是否满足
        if(evaluateCondition(condition, temperature, humid, light)){
            anyAlarmTriggered = true;
            triggeredCount++;
            
            // 生成告警内容
            QString content = QString("%1: 触发条件[%2], 当前值 温度=%3℃, 湿度=%4%%, 光照=%5Lux")
                             .arg(description)
                             .arg(condition)
                             .arg(temperature, 0, 'f', 1)
                             .arg(humid, 0, 'f', 1)
                             .arg(light, 0, 'f', 1);
            
            // 获取当前时间
            QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            
            // 添加告警记录（状态为0=未处理）
            if(recordsDao->addRecord(deviceId, timestamp, 0, content, "系统自动检测: 设备数据已触发告警")){
                qDebug() << "  ✓ 触发告警:" << description;
                
                // 记录告警日志
                LogHelper::logAlarm(content, deviceId);
            }
            else{
                qDebug() << "  ✗ 告警记录添加失败";
                LogHelper::logException("自动告警检测：添加告警记录失败");
            }
        }
    }
    
    // 如果没有触发任何告警，检查是否需要自动恢复
    if(!anyAlarmTriggered){
        qDebug() << "  设备" << deviceId << "数据正常，未触发告警";
        autoResolveAlarms(deviceId);
    }
    
    return triggeredCount;
}

// 评估告警条件
bool AlarmEngine::evaluateCondition(const QString &condition, double temperature, double humid, double light)
{
    // 支持的条件格式：
    // temperature > 35
    // temperature < 10
    // humid > 80
    // humid < 30
    // light > 1000
    // light < 100
    
    QString cond = condition.trimmed();
    
    // 使用正则表达式解析条件
    QRegularExpression re("^(temperature|humid|light)\\s*([><]=?)\\s*([0-9.]+)$", 
                          QRegularExpression::CaseInsensitiveOption);
    QRegularExpressionMatch match = re.match(cond);
    
    if(!match.hasMatch()){
        qDebug() << "    条件格式错误:" << condition;
        return false;
    }
    
    QString variable = match.captured(1).toLower();
    QString op = match.captured(2);
    double threshold = match.captured(3).toDouble();
    
    // 获取对应变量的当前值
    double currentValue = 0.0;
    if(variable == "temperature"){
        currentValue = temperature;
    }
    else if(variable == "humid"){
        currentValue = humid;
    }
    else if(variable == "light"){
        currentValue = light;
    }
    else{
        qDebug() << "    未知变量:" << variable;
        return false;
    }
    
    // 评估条件
    bool result = false;
    if(op == ">"){
        result = (currentValue > threshold);
    }
    else if(op == ">="){
        result = (currentValue >= threshold);
    }
    else if(op == "<"){
        result = (currentValue < threshold);
    }
    else if(op == "<="){
        result = (currentValue <= threshold);
    }
    
    qDebug() << QString("    评估: %1 %2 %3 (当前值=%4) => %5")
                .arg(variable).arg(op).arg(threshold)
                .arg(currentValue, 0, 'f', 1)
                .arg(result ? "触发" : "正常");
    
    return result;
}

// 自动处理设备的未处理告警
void AlarmEngine::autoResolveAlarms(int deviceId)
{
    // 查询该设备所有未处理的告警（status=0）
    QList<QVariantMap> records = recordsDao->queryRecordsByDevice(deviceId);
    
    int resolvedCount = 0;
    QString handledTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    
    for(const QVariantMap &record : records){
        int status = record["status"].toInt();
        
        // 如果是未处理状态
        if(status == 0){
            int alarmId = record["alarm_id"].toInt();
            QString content = record["content"].toString();
            
            // 构建自动处理备注（包含处理时间）
            QString note = QString("[处理时间: %1] 系统自动处理: 设备数据已恢复正常").arg(handledTime);
            
            // 自动标记为已处理
            if(recordsDao->updateRecordStatus(alarmId, 1, note, "", handledTime)){
                resolvedCount++;
                qDebug() << "  ✓ 自动处理告警 ID:" << alarmId << "处理时间:" << handledTime;
                
                // 记录日志
                LogHelper::logOperation(
                    QString("设备%1告警已自动恢复: %2").arg(deviceId).arg(content), 
                    0, deviceId);
            }
        }
    }
    
    if(resolvedCount > 0){
        qDebug() << "  自动处理了" << resolvedCount << "条未处理告警，处理时间:" << handledTime;
    }
}

// 检查设备是否有未处理的告警
bool AlarmEngine::hasUnresolvedAlarms(int deviceId)
{
    QList<QVariantMap> records = recordsDao->queryRecordsByDevice(deviceId);
    
    for(const QVariantMap &record : records){
        if(record["status"].toInt() == 0){
            return true;
        }
    }
    
    return false;
}

