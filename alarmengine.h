#ifndef ALARMENGINE_H
#define ALARMENGINE_H

#include <QObject>
#include <QVariantMap>
#include <QList>
#include <QDebug>
#include "alarm_rulesdao.h"
#include "alarm_recordsdao.h"
#include "loghelper.h"

/**
 * @brief 告警检测引擎
 * 负责检测传感器数据是否触发告警规则，并自动生成/处理告警记录
 */
class AlarmEngine : public QObject
{
    Q_OBJECT

public:
    explicit AlarmEngine(QObject *parent = nullptr);
    ~AlarmEngine();
    
    /**
     * @brief 检测设备数据是否触发告警
     * @param deviceId 设备ID
     * @param temperature 温度值
     * @param humid 湿度值
     * @param light 光照值
     * @return 触发的告警数量
     */
    int checkAlarms(int deviceId, double temperature, double humid, double light);
    
private:
    AlarmRulesDao *rulesDao;      // 规则数据访问对象
    AlarmRecordsDao *recordsDao;   // 记录数据访问对象
    
    /**
     * @brief 评估告警条件是否满足
     * @param condition 条件表达式，如 "temperature > 35"
     * @param temperature 当前温度
     * @param humid 当前湿度
     * @param light 当前光照
     * @return true 如果条件满足
     */
    bool evaluateCondition(const QString &condition, double temperature, double humid, double light);
    
    /**
     * @brief 自动处理设备的未处理告警（当数据恢复正常时）
     * @param deviceId 设备ID
     */
    void autoResolveAlarms(int deviceId);
    
    /**
     * @brief 检查设备是否有未处理的告警
     * @param deviceId 设备ID
     * @return true 如果有未处理的告警
     */
    bool hasUnresolvedAlarms(int deviceId);
};

#endif // ALARMENGINE_H


