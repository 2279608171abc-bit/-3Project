#include "realtimemonitorpage.h"
#include "ui_realtimemonitorpage.h"
#include <QMessageBox>

RealtimeMonitorPage::RealtimeMonitorPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RealtimeMonitorPage),
    currentDeviceId(1)  // 默认选择设备1
{
    ui->setupUi(this);
    this->setWindowTitle("实时数据监控");
    
    // 初始化数据访问对象
    dataDao = new DataDao(this);
    dataDao->openDatabase();
    
    // 设置下拉框默认选择设备1
    ui->comboBox_device->setCurrentIndex(0);
    
    // 初始化并显示图表
    initChart();
    loadDataAndDrawChart();
    
    // 创建定时器，每5秒刷新一次数据
    refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &RealtimeMonitorPage::refreshData);
    refreshTimer->start(5000);  // 5000毫秒 = 5秒
    
    qDebug() << "实时监控：已启动自动刷新（每5秒），当前设备ID:" << currentDeviceId;
}

RealtimeMonitorPage::~RealtimeMonitorPage()
{
    if(refreshTimer){
        refreshTimer->stop();
    }
    delete ui;
}

// 初始化图表
void RealtimeMonitorPage::initChart()
{
    // 创建图表
    chart = new QChart();
    chart->setTitle(QString("设备 %1 - 传感器数据实时监控").arg(currentDeviceId));
    chart->setAnimationOptions(QChart::SeriesAnimations);
    
    // 创建图表视图
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    
    // 将图表视图添加到widget_chart中
    QVBoxLayout *layout = new QVBoxLayout(ui->widget_chart);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(chartView);
    ui->widget_chart->setLayout(layout);
}

// 加载数据并绘制图表
void RealtimeMonitorPage::loadDataAndDrawChart()
{
    // 查询选中设备的当前数据
    QVariantMap deviceData = dataDao->queryDataById(currentDeviceId);
    
    if(deviceData.isEmpty()){
        qDebug() << "设备" << currentDeviceId << "暂无数据";
        return;
    }
    
    // 更新图表标题
    chart->setTitle(QString("设备 %1 - 传感器数据实时监控").arg(currentDeviceId));
    
    // 获取传感器数值
    double temp = deviceData["temperature"].toDouble();
    double humid = deviceData["humid"].toDouble();
    double light = deviceData["light"].toDouble();
    
    qDebug() << "设备" << currentDeviceId << "当前数据: T=" << temp << ", H=" << humid << ", L=" << light;
    
    // 创建三条曲线：温度、湿度、光照（显示当前值）
    QLineSeries *tempSeries = new QLineSeries();
    tempSeries->setName(QString("温度: %.1f°C").arg(temp));
    tempSeries->append(0, temp);
    tempSeries->append(1, temp);  // 添加两个点形成水平线
    
    QLineSeries *humidSeries = new QLineSeries();
    humidSeries->setName(QString("湿度: %.1f%%").arg(humid));
    humidSeries->append(0, humid);
    humidSeries->append(1, humid);
    
    QLineSeries *lightSeries = new QLineSeries();
    lightSeries->setName(QString("光照: %.1f Lux").arg(light));
    lightSeries->append(0, light);
    lightSeries->append(1, light);
    
    // 清空旧的系列并添加新系列
    chart->removeAllSeries();
    chart->addSeries(tempSeries);
    chart->addSeries(humidSeries);
    chart->addSeries(lightSeries);
    
    // 创建X轴（时间 - 简化显示）
    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText("时间");
    axisX->setRange(0, 1);
    axisX->setVisible(false);  // 隐藏X轴，因为只显示当前值
    
    // 创建Y轴（数值）
    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("数值");
    
    // 计算Y轴范围（找出最大最小值）
    double minVal = 0;
    double maxVal = qMax(100.0, qMax(temp, qMax(humid, light)));
    
    axisY->setRange(minVal, maxVal * 1.2);  // 留20%余量
    axisY->setLabelFormat("%.1f");
    
    // 移除旧的坐标轴
    foreach(QAbstractAxis* axis, chart->axes()){
        chart->removeAxis(axis);
    }
    
    // 添加坐标轴
    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    
    // 将系列与坐标轴关联
    tempSeries->attachAxis(axisX);
    tempSeries->attachAxis(axisY);
    humidSeries->attachAxis(axisX);
    humidSeries->attachAxis(axisY);
    lightSeries->attachAxis(axisX);
    lightSeries->attachAxis(axisY);
    
    // 设置图例位置
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
}

// 返回按钮
void RealtimeMonitorPage::on_pushButton_Back_clicked()
{
    this->close();
}

// 定时刷新数据
void RealtimeMonitorPage::refreshData()
{
    qDebug() << "刷新设备" << currentDeviceId << "的实时数据...";
    loadDataAndDrawChart();
}

// 设备选择变化槽函数
void RealtimeMonitorPage::on_comboBox_device_currentIndexChanged(int index)
{
    // 设备ID从1开始，索引从0开始，所以需要+1
    currentDeviceId = index + 1;
    
    qDebug() << "切换到设备" << currentDeviceId;
    
    // 立即加载新设备的数据
    loadDataAndDrawChart();
}
