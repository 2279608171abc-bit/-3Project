#include "logmanager.h"
#include "ui_logmanager.h"
#include <QHeaderView>
#include "loghelper.h"

LogManager::LogManager(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LogManager)
{
    ui->setupUi(this);
    this->setWindowTitle("日志管理系统");
    
    // 初始化数据访问对象
    logsDao = new SystemLogsDao(this);
    logsDao->openDatabase();
    
    // 初始化UI
    initUI();
    
    // 加载日志
    loadLogs();
    
    // 更新统计信息
    updateStatistics();
}

LogManager::~LogManager()
{
    delete ui;
}

// 初始化UI
void LogManager::initUI()
{
    // 初始化日志类型下拉框
    ui->comboBox_logType->clear();
    ui->comboBox_logType->addItem("全部日志", "all");
    ui->comboBox_logType->addItem("系统日志", "system");
    ui->comboBox_logType->addItem("操作日志", "operation");
    ui->comboBox_logType->addItem("告警日志", "alarm");
    ui->comboBox_logType->addItem("异常日志", "exception");
    
    // 设置日期编辑器
    ui->dateEdit_start->setDate(QDate::currentDate().addDays(-30));
    ui->dateEdit_end->setDate(QDate::currentDate());
    ui->dateEdit_start->setDisplayFormat("yyyy-MM-dd");
    ui->dateEdit_end->setDisplayFormat("yyyy-MM-dd");
    
    // 设置关键词搜索框提示
    ui->lineEdit_keyword->setPlaceholderText("输入关键词搜索日志内容...");
    
    // 配置表格
    ui->tableView_logs->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_logs->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView_logs->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView_logs->setAlternatingRowColors(true);
    ui->tableView_logs->horizontalHeader()->setStretchLastSection(true);
    
    // 创建表格模型
    model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels(QStringList() << "日志ID" << "时间戳" << "类型" << "日志内容" << "用户ID" << "设备ID");
    ui->tableView_logs->setModel(model);
}

// 加载日志
void LogManager::loadLogs()
{
    QList<QVariantMap> logs = logsDao->queryAllLogs();
    displayLogsData(logs);
}

// 显示日志数据
void LogManager::displayLogsData(const QList<QVariantMap> &dataList)
{
    model->removeRows(0, model->rowCount());
    
    for(const QVariantMap &data : dataList){
        QList<QStandardItem*> row;
        
        row << new QStandardItem(data["log_id"].toString());
        row << new QStandardItem(data["timestamp"].toString());
        
        // 日志类型（带颜色）
        QString logType = data["log_type"].toString();
        QStandardItem *typeItem = new QStandardItem(logType);
        typeItem->setBackground(QBrush(getLogTypeColor(logType)));
        row << typeItem;
        
        row << new QStandardItem(data["content"].toString());
        row << new QStandardItem(data["user_id"].isNull() ? "-" : data["user_id"].toString());
        row << new QStandardItem(data["device_id"].isNull() ? "-" : data["device_id"].toString());
        
        model->appendRow(row);
    }
    
    // 调整列宽
    ui->tableView_logs->setColumnWidth(0, 80);   // ID
    ui->tableView_logs->setColumnWidth(1, 150);  // 时间
    ui->tableView_logs->setColumnWidth(2, 100);  // 类型
    ui->tableView_logs->setColumnWidth(3, 400);  // 内容
    ui->tableView_logs->setColumnWidth(4, 80);   // 用户
    ui->tableView_logs->setColumnWidth(5, 80);   // 设备
}

// 获取日志类型的颜色
QColor LogManager::getLogTypeColor(const QString &logType)
{
    if(logType == "system"){
        return QColor(144, 238, 144);  // 浅绿色
    } else if(logType == "operation"){
        return QColor(135, 206, 235);  // 天蓝色
    } else if(logType == "alarm"){
        return QColor(255, 215, 0);    // 金黄色
    } else if(logType == "exception"){
        return QColor(255, 107, 107);  // 浅红色
    }
    return QColor(255, 255, 255);  // 白色
}

// 更新统计信息
void LogManager::updateStatistics()
{
    QVariantMap stats = logsDao->getLogStatistics();
    
    int total = stats["total"].toInt();
    int system = stats["system"].toInt();
    int operation = stats["operation"].toInt();
    int alarm = stats["alarm"].toInt();
    int exception = stats["exception"].toInt();
    
    QString statsText = QString("共 %1 条日志 | 系统:%2 | 操作:%3 | 告警:%4 | 异常:%5")
                        .arg(total).arg(system).arg(operation).arg(alarm).arg(exception);
    
    ui->label_stats->setText(statsText);
}

// 查询按钮
void LogManager::on_btn_query_clicked()
{
    QString logType = ui->comboBox_logType->currentData().toString();
    QString startDate = ui->dateEdit_start->date().toString("yyyy-MM-dd");
    QString endDate = ui->dateEdit_end->date().toString("yyyy-MM-dd");
    QString keyword = ui->lineEdit_keyword->text().trimmed();
    
    QList<QVariantMap> logs = logsDao->queryLogs(logType, startDate, endDate, keyword);
    
    if(logs.isEmpty()){
        QMessageBox::information(this, "提示", "未查询到符合条件的日志！");
    }
    
    displayLogsData(logs);
    
    // 更新统计信息（显示查询结果的统计）
    int systemCount = 0, operationCount = 0, alarmCount = 0, exceptionCount = 0;
    for(const QVariantMap &log : logs){
        QString type = log["log_type"].toString();
        if(type == "system") systemCount++;
        else if(type == "operation") operationCount++;
        else if(type == "alarm") alarmCount++;
        else if(type == "exception") exceptionCount++;
    }
    
    QString statsText = QString("查询结果: %1 条 | 系统:%2 | 操作:%3 | 告警:%4 | 异常:%5")
                        .arg(logs.size()).arg(systemCount).arg(operationCount).arg(alarmCount).arg(exceptionCount);
    ui->label_stats->setText(statsText);
    
    // 记录查询日志（简化记录）
    QString queryInfo = QString("类型:%1,时间:%2~%3").arg(logType).arg(startDate).arg(endDate);
    if(!keyword.isEmpty()){
        queryInfo += ",关键词:" + keyword;
    }
    LogHelper::logOperation("管理员查询日志：" + queryInfo);
}

// 刷新按钮
void LogManager::on_btn_refresh_clicked()
{
    loadLogs();
    updateStatistics();
    QMessageBox::information(this, "提示", "日志列表已刷新！");
}

// 清空条件按钮
void LogManager::on_btn_clear_clicked()
{
    ui->comboBox_logType->setCurrentIndex(0);
    ui->dateEdit_start->setDate(QDate::currentDate().addDays(-30));
    ui->dateEdit_end->setDate(QDate::currentDate());
    ui->lineEdit_keyword->clear();
    
    loadLogs();
    updateStatistics();
}

// 导出CSV按钮
void LogManager::on_btn_export_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "导出日志", 
                                                   "logs_" + QDate::currentDate().toString("yyyyMMdd") + ".csv",
                                                   "CSV文件 (*.csv)");
    
    if(fileName.isEmpty()){
        return;
    }
    
    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QMessageBox::critical(this, "错误", "无法创建文件！");
        return;
    }
    
    QTextStream out(&file);
    out.setCodec("UTF-8");  // 设置UTF-8编码
    
    // 写入表头
    out << "日志ID,时间戳,日志类型,日志内容,用户ID,设备ID\n";
    
    // 写入数据
    for(int row = 0; row < model->rowCount(); row++){
        for(int col = 0; col < model->columnCount(); col++){
            QString value = model->item(row, col)->text();
            // 处理包含逗号的内容，用引号包围
            if(value.contains(",")){
                value = "\"" + value + "\"";
            }
            out << value;
            if(col < model->columnCount() - 1){
                out << ",";
            }
        }
        out << "\n";
    }
    
    file.close();
    
    QMessageBox::information(this, "成功", 
                            QString("成功导出 %1 条日志到：\n%2").arg(model->rowCount()).arg(fileName));
    
    // 记录导出日志
    LogHelper::logOperation("管理员导出日志：共" + QString::number(model->rowCount()) + "条");
}

// 返回按钮
void LogManager::on_btn_back_clicked()
{
    this->close();
}

