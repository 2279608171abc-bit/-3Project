#include "alertmanager.h"
#include "ui_alertmanager.h"
#include <QStandardItemModel>
#include <QHeaderView>

AlertManager::AlertManager(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AlertManager),
    selectedRuleId(-1),
    selectedRecordId(-1)
{
    ui->setupUi(this);
    this->setWindowTitle("告警管理模块");
    
    // 初始化数据访问对象
    rulesDao = new AlarmRulesDao(this);
    recordsDao = new AlarmRecordsDao(this);
    
    // 打开数据库
    rulesDao->openDatabase();
    recordsDao->openDatabase();
    
    // 初始化UI
    initUI();
    initRulesTab();
    initRecordsTab();
    initStatisticsTab();
}

AlertManager::~AlertManager()
{
    delete ui;
}

// 初始化UI
void AlertManager::initUI()
{
    // 设置Tab切换到第一个
    ui->tabWidget_alert->setCurrentIndex(0);
}

// 初始化告警规则管理Tab
void AlertManager::initRulesTab()
{
    // 初始化设备下拉框（1-8个设备）
    ui->comboBox_device->clear();
    for(int i = 1; i <= 8; i++){
        ui->comboBox_device->addItem(QString("设备 %1").arg(i), i);
    }
    
    // 初始化动作下拉框
    ui->comboBox_action->clear();
    ui->comboBox_action->addItem("发送邮件 (Send email)", "Send email");
    ui->comboBox_action->addItem("发送短信 (Send SMS)", "Send SMS");
    ui->comboBox_action->addItem("关闭设备 (Shut down)", "Shut down device");
    ui->comboBox_action->addItem("通知用户 (Notify)", "Notify user");
    ui->comboBox_action->addItem("记录日志 (Log)", "Record in system log");
    ui->comboBox_action->addItem("触发蜂鸣器 (Buzzer)", "Trigger buzzer");
    
    // 设置输入框提示
    ui->lineEdit_desc->setPlaceholderText("例如: 高温告警");
    ui->lineEdit_cond->setPlaceholderText("例如: temperature > 35");
    
    // 配置表格
    ui->tableView_rules->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_rules->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView_rules->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView_rules->setAlternatingRowColors(true);
    ui->tableView_rules->horizontalHeader()->setStretchLastSection(true);
    
    // 加载数据
    loadRules();
}

// 初始化告警记录查看Tab
void AlertManager::initRecordsTab()
{
    // 初始化设备下拉框
    ui->comboBox_device2->clear();
    ui->comboBox_device2->addItem("全部设备", 0);
    for(int i = 1; i <= 8; i++){
        ui->comboBox_device2->addItem(QString("设备 %1").arg(i), i);
    }
    
    // 初始化状态下拉框
    ui->comboBox_status->clear();
    ui->comboBox_status->addItem("全部状态", -1);
    ui->comboBox_status->addItem("未处理", 0);
    ui->comboBox_status->addItem("已处理", 1);
    
    // 设置日期编辑器（默认显示最近一年的数据）
    ui->dateEdit_start->setDate(QDate::currentDate().addYears(-1));
    ui->dateEdit_end->setDate(QDate::currentDate().addDays(1));  // 包含今天的所有数据
    ui->dateEdit_start->setDisplayFormat("yyyy-MM-dd");
    ui->dateEdit_end->setDisplayFormat("yyyy-MM-dd");
    
    // 配置表格
    ui->tableView_records->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_records->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->tableView_records->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView_records->setAlternatingRowColors(true);
    ui->tableView_records->horizontalHeader()->setStretchLastSection(true);
    
    // 加载数据
    loadRecords();
}

// 初始化告警统计Tab
void AlertManager::initStatisticsTab()
{
    // 初始化设备下拉框（用于按设备统计）
    ui->comboBox_device3->clear();
    ui->comboBox_device3->addItem("全部设备", 0);
    for(int i = 1; i <= 8; i++){
        ui->comboBox_device3->addItem(QString("设备 %1").arg(i), i);
    }
    
    // 隐藏不需要的控件
    ui->label_type->setVisible(false);
    ui->comboBox_type->setVisible(false);
    ui->label_status2->setVisible(false);
    ui->comboBox_status2->setVisible(false);
    
    // 配置表格显示统计信息
    ui->tableView_notify->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_notify->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView_notify->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView_notify->setAlternatingRowColors(true);
    ui->tableView_notify->horizontalHeader()->setStretchLastSection(true);
    
    // 初始化统计表格
    QStandardItemModel *model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels(QStringList() << "设备ID" << "设备名称" << "总告警数" << "未处理" << "已处理" << "处理率(%)");
    ui->tableView_notify->setModel(model);
    
    // 加载统计数据
    loadStatistics();
}

// ===========================================
// Tab 1: 告警规则管理
// ===========================================

// 加载规则
void AlertManager::loadRules()
{
    QList<QVariantMap> rules = rulesDao->queryAllRules();
    displayRulesData(rules);
}

// 显示规则数据
void AlertManager::displayRulesData(const QList<QVariantMap> &dataList)
{
    QStandardItemModel *model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels(QStringList() << "规则ID" << "设备ID" << "描述" << "条件" << "动作");
    
    for(const QVariantMap &data : dataList){
        QList<QStandardItem*> row;
        row << new QStandardItem(data["rule_id"].toString());
        row << new QStandardItem(data["device_id"].toString());
        row << new QStandardItem(data["description"].toString());
        row << new QStandardItem(data["condition"].toString());
        row << new QStandardItem(data["action"].toString());
        model->appendRow(row);
    }
    
    ui->tableView_rules->setModel(model);
    ui->tableView_rules->resizeColumnsToContents();
}

// 添加规则
void AlertManager::on_btn_addRule_clicked()
{
    int deviceId = ui->comboBox_device->currentData().toInt();
    QString desc = ui->lineEdit_desc->text().trimmed();
    QString cond = ui->lineEdit_cond->text().trimmed();
    QString action = ui->comboBox_action->currentData().toString();
    
    if(desc.isEmpty() || cond.isEmpty()){
        QMessageBox::warning(this, "警告", "请填写完整的规则信息！");
        return;
    }
    
    if(rulesDao->addRule(deviceId, desc, cond, action)){
        QMessageBox::information(this, "成功", "规则添加成功！");
        clearRuleInputs();
        loadRules();
        
        // 记录添加规则日志
        LogHelper::logOperation("管理员创建告警规则：" + desc, 0, deviceId);
    } else {
        QMessageBox::critical(this, "错误", "规则添加失败！");
        LogHelper::logException("创建告警规则失败");
    }
}

// 编辑规则
void AlertManager::on_btn_editRule_clicked()
{
    if(selectedRuleId == -1){
        QMessageBox::warning(this, "警告", "请先选择要编辑的规则！");
        return;
    }
    
    int deviceId = ui->comboBox_device->currentData().toInt();
    QString desc = ui->lineEdit_desc->text().trimmed();
    QString cond = ui->lineEdit_cond->text().trimmed();
    QString action = ui->comboBox_action->currentData().toString();
    
    if(desc.isEmpty() || cond.isEmpty()){
        QMessageBox::warning(this, "警告", "请填写完整的规则信息！");
        return;
    }
    
    if(rulesDao->updateRule(selectedRuleId, deviceId, desc, cond, action)){
        QMessageBox::information(this, "成功", "规则更新成功！");
        clearRuleInputs();
        loadRules();
        
        // 记录修改规则日志
        LogHelper::logOperation("管理员修改告警规则：" + desc, 0, deviceId);
        
        selectedRuleId = -1;
    } else {
        QMessageBox::critical(this, "错误", "规则更新失败！");
        LogHelper::logException("修改告警规则失败");
    }
}

// 删除规则
void AlertManager::on_btn_delRule_clicked()
{
    if(selectedRuleId == -1){
        QMessageBox::warning(this, "警告", "请先选择要删除的规则！");
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认删除",
        "确定要删除选中的规则吗？",
        QMessageBox::Yes | QMessageBox::No
    );
    
    if(reply == QMessageBox::Yes){
        if(rulesDao->deleteRule(selectedRuleId)){
            QMessageBox::information(this, "成功", "规则删除成功！");
            clearRuleInputs();
            loadRules();
            
            // 记录删除规则日志
            LogHelper::logOperation("管理员删除告警规则ID:" + QString::number(selectedRuleId));
            
            selectedRuleId = -1;
        } else {
            QMessageBox::critical(this, "错误", "规则删除失败！");
            LogHelper::logException("删除告警规则失败");
        }
    }
}

// 刷新规则
void AlertManager::on_btn_refreshRule_clicked()
{
    loadRules();
    clearRuleInputs();
    selectedRuleId = -1;
    QMessageBox::information(this, "提示", "规则列表已刷新！");
}

// 规则表格点击事件
void AlertManager::on_tableView_rules_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;
    
    int row = index.row();
    QAbstractItemModel *model = ui->tableView_rules->model();
    
    selectedRuleId = model->data(model->index(row, 0)).toInt();
    int deviceId = model->data(model->index(row, 1)).toInt();
    QString desc = model->data(model->index(row, 2)).toString();
    QString cond = model->data(model->index(row, 3)).toString();
    QString action = model->data(model->index(row, 4)).toString();
    
    // 填充到输入框
    ui->comboBox_device->setCurrentIndex(deviceId - 1);
    ui->lineEdit_desc->setText(desc);
    ui->lineEdit_cond->setText(cond);
    
    // 设置动作下拉框
    for(int i = 0; i < ui->comboBox_action->count(); i++){
        if(ui->comboBox_action->itemData(i).toString() == action){
            ui->comboBox_action->setCurrentIndex(i);
            break;
        }
    }
    
    qDebug() << "选中规则 ID:" << selectedRuleId;
}

// 清空规则输入
void AlertManager::clearRuleInputs()
{
    ui->lineEdit_desc->clear();
    ui->lineEdit_cond->clear();
    ui->comboBox_device->setCurrentIndex(0);
    ui->comboBox_action->setCurrentIndex(0);
}

// ===========================================
// Tab 2: 告警记录查看
// ===========================================

// 加载记录（根据界面上的查询条件）
void AlertManager::loadRecords()
{
    int deviceId = ui->comboBox_device2->currentData().toInt();
    int status = ui->comboBox_status->currentData().toInt();
    QString startDate = ui->dateEdit_start->date().toString("yyyy-MM-dd");
    QString endDate = ui->dateEdit_end->date().toString("yyyy-MM-dd");
    
    QList<QVariantMap> records = recordsDao->queryRecords(deviceId, status, startDate, endDate);
    displayRecordsData(records);
    
    qDebug() << "加载告警记录：设备ID=" << deviceId << ", 状态=" << status 
             << ", 开始日期=" << startDate << ", 结束日期=" << endDate 
             << ", 查询到" << records.size() << "条记录";
}

// 显示记录数据
void AlertManager::displayRecordsData(const QList<QVariantMap> &dataList)
{
    QStandardItemModel *model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels(QStringList() << "告警ID" << "设备ID" << "告警时间" << "状态" 
                                                    << "处理时间" << "告警内容" << "备注");
    
    for(const QVariantMap &data : dataList){
        QList<QStandardItem*> row;
        row << new QStandardItem(data["alarm_id"].toString());
        row << new QStandardItem(data["device_id"].toString());
        row << new QStandardItem(data["timestamp"].toString());
        
        int status = data["status"].toInt();
        row << new QStandardItem(status == 0 ? "未处理" : "已处理");
        
        // 处理时间（如果为空显示 "-"）
        QString handledTime = data["handled_time"].toString();
        row << new QStandardItem(handledTime.isEmpty() ? "-" : handledTime);
        
        row << new QStandardItem(data["content"].toString());
        row << new QStandardItem(data["note"].toString());
        model->appendRow(row);
    }
    
    ui->tableView_records->setModel(model);
    ui->tableView_records->resizeColumnsToContents();
}

// 查询记录
void AlertManager::on_btn_queryRecord_clicked()
{
    int deviceId = ui->comboBox_device2->currentData().toInt();
    int status = ui->comboBox_status->currentData().toInt();
    QString startDate = ui->dateEdit_start->date().toString("yyyy-MM-dd");
    QString endDate = ui->dateEdit_end->date().toString("yyyy-MM-dd");
    
    QList<QVariantMap> records = recordsDao->queryRecords(deviceId, status, startDate, endDate);
    
    if(records.isEmpty()){
        QMessageBox::information(this, "提示", "未查询到符合条件的记录！");
    }
    
    displayRecordsData(records);
}

// 刷新记录
void AlertManager::on_btn_refreshRecord_clicked()
{
    loadRecords();
    QMessageBox::information(this, "提示", "记录列表已刷新！");
}

// 处理告警
void AlertManager::on_btn_handleRecord_clicked()
{
    QModelIndexList selectedRows = ui->tableView_records->selectionModel()->selectedRows();
    
    if(selectedRows.isEmpty()){
        QMessageBox::warning(this, "警告", "请先选择要处理的告警记录！");
        return;
    }
    
    // 弹出输入框，输入处理备注
    bool ok;
    QString note = QInputDialog::getText(this, "处理告警",
                                        "请输入处理备注（可选）：",
                                        QLineEdit::Normal,
                                        "", &ok);
    
    if(!ok) return;
    
    // 获取当前处理时间
    QString handledTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    
    // 如果有备注，将处理时间添加到备注中
    QString fullNote = note;
    if(!note.isEmpty()){
        fullNote = QString("[处理时间: %1] %2").arg(handledTime).arg(note);
    } else {
        fullNote = QString("[处理时间: %1] 手动处理").arg(handledTime);
    }
    
    QAbstractItemModel *model = ui->tableView_records->model();
    int successCount = 0;
    
    for(const QModelIndex &index : selectedRows){
        int row = index.row();
        int alarmId = model->data(model->index(row, 0)).toInt();
        int deviceId = model->data(model->index(row, 1)).toInt();
        QString content = model->data(model->index(row, 5)).toString();  // 告警内容现在在第5列
        
        if(recordsDao->updateRecordStatus(alarmId, 1, fullNote, "", handledTime)){
            successCount++;
            
            // 记录处理告警日志
            LogHelper::logAlarm("告警已手动处理：" + content + " (备注:" + note + ")", deviceId);
        }
    }
    
    QMessageBox::information(this, "完成", 
                            QString("成功处理 %1 条告警记录！\n处理时间：%2").arg(successCount).arg(handledTime));
    loadRecords();
}

// 记录表格点击事件
void AlertManager::on_tableView_records_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;
    
    int row = index.row();
    QAbstractItemModel *model = ui->tableView_records->model();
    
    selectedRecordId = model->data(model->index(row, 0)).toInt();
    qDebug() << "选中记录 ID:" << selectedRecordId;
}

// ===========================================
// Tab 3: 告警统计
// ===========================================

// 加载统计数据
void AlertManager::loadStatistics()
{
    QList<QVariantMap> allRecords = recordsDao->queryAllRecords();
    
    // 统计每个设备的告警情况
    QMap<int, int> totalCount;      // 设备ID -> 总告警数
    QMap<int, int> unhandledCount;  // 设备ID -> 未处理数
    QMap<int, int> handledCount;    // 设备ID -> 已处理数
    
    for(const QVariantMap &record : allRecords){
        int deviceId = record["device_id"].toInt();
        int status = record["status"].toInt();
        
        totalCount[deviceId]++;
        
        if(status == 0){
            unhandledCount[deviceId]++;
        } else {
            handledCount[deviceId]++;
        }
    }
    
    // 构建统计表格
    QStandardItemModel *model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels(QStringList() << "设备ID" << "设备名称" << "总告警数" << "未处理" << "已处理" << "处理率(%)");
    
    // 统计所有设备（1-8）
    for(int deviceId = 1; deviceId <= 8; deviceId++){
        int total = totalCount.value(deviceId, 0);
        int unhandled = unhandledCount.value(deviceId, 0);
        int handled = handledCount.value(deviceId, 0);
        double rate = (total > 0) ? (handled * 100.0 / total) : 0.0;
        
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(deviceId));
        row << new QStandardItem(QString("设备 %1").arg(deviceId));
        row << new QStandardItem(QString::number(total));
        row << new QStandardItem(QString::number(unhandled));
        row << new QStandardItem(QString::number(handled));
        row << new QStandardItem(QString::number(rate, 'f', 1));
        
        model->appendRow(row);
    }
    
    // 添加汇总行
    int grandTotal = 0, grandUnhandled = 0, grandHandled = 0;
    for(int deviceId = 1; deviceId <= 8; deviceId++){
        grandTotal += totalCount.value(deviceId, 0);
        grandUnhandled += unhandledCount.value(deviceId, 0);
        grandHandled += handledCount.value(deviceId, 0);
    }
    double grandRate = (grandTotal > 0) ? (grandHandled * 100.0 / grandTotal) : 0.0;
    
    QList<QStandardItem*> summaryRow;
    QStandardItem *summaryLabel = new QStandardItem("汇总");
    summaryLabel->setFont(QFont("黑体", 10, QFont::Bold));
    summaryRow << summaryLabel;
    summaryRow << new QStandardItem("全部设备");
    summaryRow << new QStandardItem(QString::number(grandTotal));
    summaryRow << new QStandardItem(QString::number(grandUnhandled));
    summaryRow << new QStandardItem(QString::number(grandHandled));
    summaryRow << new QStandardItem(QString::number(grandRate, 'f', 1));
    
    // 设置汇总行样式
    for(QStandardItem *item : summaryRow){
        item->setBackground(QBrush(QColor(230, 230, 250)));
    }
    
    model->appendRow(summaryRow);
    
    ui->tableView_notify->setModel(model);
    ui->tableView_notify->resizeColumnsToContents();
    
    qDebug() << "统计完成: 总告警" << grandTotal << ", 未处理" << grandUnhandled << ", 已处理" << grandHandled;
}

// 查询统计（按设备筛选）
void AlertManager::on_btn_queryNotify_clicked()
{
    int deviceId = ui->comboBox_device3->currentData().toInt();
    
    if(deviceId == 0){
        // 全部设备 - 重新加载完整统计
        loadStatistics();
    } else {
        // 按设备统计
        QList<QVariantMap> records = recordsDao->queryRecordsByDevice(deviceId);
        
        int total = records.size();
        int unhandled = 0;
        int handled = 0;
        
        for(const QVariantMap &record : records){
            if(record["status"].toInt() == 0){
                unhandled++;
            } else {
                handled++;
            }
        }
        
        double rate = (total > 0) ? (handled * 100.0 / total) : 0.0;
        
        // 显示单个设备统计
        QStandardItemModel *model = new QStandardItemModel(this);
        model->setHorizontalHeaderLabels(QStringList() << "设备ID" << "设备名称" << "总告警数" << "未处理" << "已处理" << "处理率(%)");
        
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(deviceId));
        row << new QStandardItem(QString("设备 %1").arg(deviceId));
        row << new QStandardItem(QString::number(total));
        row << new QStandardItem(QString::number(unhandled));
        row << new QStandardItem(QString::number(handled));
        row << new QStandardItem(QString::number(rate, 'f', 1));
        
        model->appendRow(row);
        
        ui->tableView_notify->setModel(model);
        ui->tableView_notify->resizeColumnsToContents();
        
        QMessageBox::information(this, "统计结果", 
                                QString("设备 %1 统计：\n"
                                       "总告警数：%2\n"
                                       "未处理：%3\n"
                                       "已处理：%4\n"
                                       "处理率：%5%")
                                .arg(deviceId).arg(total).arg(unhandled).arg(handled).arg(rate, 0, 'f', 1));
    }
}

// 刷新统计
void AlertManager::on_btn_refreshNotify_clicked()
{
    loadStatistics();
    QMessageBox::information(this, "提示", "统计数据已刷新！");
}
