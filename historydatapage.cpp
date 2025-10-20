#include "historydatapage.h"
#include "ui_historydatapage.h"
#include <QMessageBox>
#include <QHeaderView>

HistoryDataPage::HistoryDataPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::HistoryDataPage)
{
    ui->setupUi(this);
    this->setWindowTitle("历史数据查询");
    
    // 初始化数据访问对象
    dataDao = new DataDao(this);
    dataDao->openDatabase();
    
    // 初始化表格
    initTable();
    
    // 初始化图表
    initChart();
    
    // 设置日期输入框的提示文本
    ui->lineEdit_dateStart->setPlaceholderText("格式: 2025/10/15");
    ui->lineEdit_dateEnd->setPlaceholderText("格式: 2025/10/18");
}

HistoryDataPage::~HistoryDataPage()
{
    delete ui;
}

// 初始化表格
void HistoryDataPage::initTable()
{
    // 设置列数和列标题
    ui->tableWidget->setColumnCount(6);
    QStringList headers;
    headers << "数据ID" << "设备ID" << "时间戳" << "温度(°C)" << "湿度(%)" << "光照(Lux)";
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    
    // 设置表格属性
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);  // 只读
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);  // 选择整行
    ui->tableWidget->setAlternatingRowColors(true);  // 交替行颜色
}

// 初始化图表
void HistoryDataPage::initChart()
{
    // 创建图表
    chart = new QChart();
    chart->setTitle("历史数据柱状图");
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

// 查询按钮
void HistoryDataPage::on_pushButton_querry_clicked()
{
    QString startDate = ui->lineEdit_dateStart->text().trimmed();
    QString endDate = ui->lineEdit_dateEnd->text().trimmed();
    
    if(startDate.isEmpty() || endDate.isEmpty()){
        QMessageBox::warning(this, "警告", "请输入开始时间和结束时间！\n格式: 2025/10/15");
        return;
    }
    
    // 查询数据
    QList<QVariantMap> dataList = dataDao->queryDataByDateRange(startDate, endDate);
    
    if(dataList.isEmpty()){
        QMessageBox::information(this, "提示", "未查询到数据！\n请检查日期范围是否正确。");
        ui->tableWidget->setRowCount(0);
        chart->removeAllSeries();
        return;
    }
    
    // 显示数据到表格
    displayDataInTable(dataList);
    
    // 绘制柱状图
    drawBarChart(dataList);
    
    QMessageBox::information(this, "查询成功", QString("共查询到 %1 条数据").arg(dataList.size()));
}

// 显示数据到表格
void HistoryDataPage::displayDataInTable(const QList<QVariantMap> &dataList)
{
    ui->tableWidget->setRowCount(dataList.size());
    
    for(int i = 0; i < dataList.size(); i++){
        QVariantMap data = dataList[i];
        
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(data["data_id"].toString()));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(data["device_id"].toString()));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(data["timestamp"].toString()));
        ui->tableWidget->setItem(i, 3, new QTableWidgetItem(QString::number(data["temperature"].toDouble(), 'f', 1)));
        ui->tableWidget->setItem(i, 4, new QTableWidgetItem(QString::number(data["humid"].toDouble(), 'f', 1)));
        ui->tableWidget->setItem(i, 5, new QTableWidgetItem(QString::number(data["light"].toDouble(), 'f', 1)));
    }
}

// 绘制柱状图
void HistoryDataPage::drawBarChart(const QList<QVariantMap> &dataList)
{
    // 创建柱状图系列
    QBarSeries *series = new QBarSeries();
    
    // 创建三个柱状集合：温度、湿度、光照
    QBarSet *tempSet = new QBarSet("温度(°C)");
    QBarSet *humidSet = new QBarSet("湿度(%)");
    QBarSet *lightSet = new QBarSet("光照(Lux/10)");  // 光照值除以10以便显示
    
    // 创建分类列表（X轴标签）
    QStringList categories;
    
    // 填充数据
    for(const QVariantMap &data : dataList){
        *tempSet << data["temperature"].toDouble();
        *humidSet << data["humid"].toDouble();
        *lightSet << data["light"].toDouble() / 10.0;  // 光照值缩小10倍
        
        // X轴标签：使用data_id
        categories << QString("ID%1").arg(data["data_id"].toInt());
    }
    
    // 添加柱状集合到系列
    series->append(tempSet);
    series->append(humidSet);
    series->append(lightSet);
    
    // 清空旧的系列并添加新系列
    chart->removeAllSeries();
    chart->addSeries(series);
    
    // 创建X轴（分类轴）
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    axisX->setTitleText("数据ID");
    
    // 创建Y轴（数值轴）
    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("数值");
    axisY->setRange(0, 100);
    axisY->setLabelFormat("%.1f");
    
    // 移除旧的坐标轴
    foreach(QAbstractAxis* axis, chart->axes()){
        chart->removeAxis(axis);
    }
    
    // 添加坐标轴
    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    
    // 将系列与坐标轴关联
    series->attachAxis(axisX);
    series->attachAxis(axisY);
    
    // 设置图例位置
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
}

// 返回按钮
void HistoryDataPage::on_pushButton_Back_clicked()
{
    this->close();
}
