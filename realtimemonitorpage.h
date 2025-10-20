#ifndef REALTIMEMONITORPAGE_H
#define REALTIMEMONITORPAGE_H

#include <QWidget>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QVBoxLayout>
#include <QTimer>
#include "datadao.h"

QT_CHARTS_USE_NAMESPACE

namespace Ui {
class RealtimeMonitorPage;
}

class RealtimeMonitorPage : public QWidget
{
    Q_OBJECT

public:
    explicit RealtimeMonitorPage(QWidget *parent = nullptr);
    ~RealtimeMonitorPage();

private slots:
    void on_pushButton_Back_clicked();
    void refreshData();  // 定时刷新槽函数
    void on_comboBox_device_currentIndexChanged(int index);  // 设备选择变化槽函数

private:
    Ui::RealtimeMonitorPage *ui;
    DataDao *dataDao;
    QChart *chart;
    QChartView *chartView;
    QTimer *refreshTimer;  // 定时器
    int currentDeviceId;  // 当前选择的设备ID
    
    // 初始化图表
    void initChart();
    // 加载数据并绘制图表
    void loadDataAndDrawChart();
};

#endif // REALTIMEMONITORPAGE_H
