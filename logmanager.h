#ifndef LOGMANAGER_H
#define LOGMANAGER_H

#include <QWidget>
#include <QStandardItemModel>
#include <QMessageBox>
#include <QFileDialog>
#include <QTextStream>
#include <QFile>
#include "systemlogsdao.h"

namespace Ui {
class LogManager;
}

class LogManager : public QWidget
{
    Q_OBJECT

public:
    explicit LogManager(QWidget *parent = nullptr);
    ~LogManager();

private slots:
    void on_btn_query_clicked();
    void on_btn_refresh_clicked();
    void on_btn_clear_clicked();
    void on_btn_export_clicked();
    void on_btn_back_clicked();

private:
    Ui::LogManager *ui;
    SystemLogsDao *logsDao;
    QStandardItemModel *model;
    
    // 初始化UI
    void initUI();
    
    // 加载日志数据
    void loadLogs();
    
    // 显示日志数据
    void displayLogsData(const QList<QVariantMap> &dataList);
    
    // 更新统计信息
    void updateStatistics();
    
    // 获取日志类型的颜色
    QColor getLogTypeColor(const QString &logType);
};

#endif // LOGMANAGER_H







