#ifndef ALERTMANAGER_H
#define ALERTMANAGER_H

#include <QWidget>
#include <QMessageBox>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QInputDialog>
#include "alarm_rulesdao.h"
#include "alarm_recordsdao.h"
#include "loghelper.h"

namespace Ui {
class AlertManager;
}

class AlertManager : public QWidget
{
    Q_OBJECT

public:
    explicit AlertManager(QWidget *parent = nullptr);
    ~AlertManager();

private slots:
    // Tab 1: 告警规则管理
    void on_btn_addRule_clicked();
    void on_btn_editRule_clicked();
    void on_btn_delRule_clicked();
    void on_btn_refreshRule_clicked();
    void on_tableView_rules_clicked(const QModelIndex &index);
    
    // Tab 2: 告警记录查看
    void on_btn_queryRecord_clicked();
    void on_btn_refreshRecord_clicked();
    void on_btn_handleRecord_clicked();
    void on_tableView_records_clicked(const QModelIndex &index);
    
    // Tab 3: 告警统计
    void on_btn_queryNotify_clicked();
    void on_btn_refreshNotify_clicked();
    void loadStatistics();  // 加载统计数据

private:
    Ui::AlertManager *ui;
    
    // 数据访问对象
    AlarmRulesDao *rulesDao;
    AlarmRecordsDao *recordsDao;
    
    // 数据模型
    QSqlTableModel *rulesModel;
    QSqlTableModel *recordsModel;
    QSqlQueryModel *queryModel;
    
    // 当前选中的ID
    int selectedRuleId;
    int selectedRecordId;
    
    // 初始化函数
    void initUI();
    void initRulesTab();
    void initRecordsTab();
    void initStatisticsTab();
    
    // 辅助函数
    void loadRules();
    void loadRecords();
    void displayRulesData(const QList<QVariantMap> &dataList);
    void displayRecordsData(const QList<QVariantMap> &dataList);
    void clearRuleInputs();
};

#endif // ALERTMANAGER_H
