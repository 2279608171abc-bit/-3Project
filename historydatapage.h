#ifndef HISTORYDATAPAGE_H
#define HISTORYDATAPAGE_H

#include <QWidget>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QVBoxLayout>
#include "datadao.h"

QT_CHARTS_USE_NAMESPACE

namespace Ui {
class HistoryDataPage;
}

class HistoryDataPage : public QWidget
{
    Q_OBJECT

public:
    explicit HistoryDataPage(QWidget *parent = nullptr);
    ~HistoryDataPage();

private slots:
    void on_pushButton_Back_clicked();
    void on_pushButton_querry_clicked();

private:
    Ui::HistoryDataPage *ui;
    DataDao *dataDao;
    QChart *chart;
    QChartView *chartView;
    
    // 初始化图表
    void initChart();
    // 初始化表格
    void initTable();
    // 显示数据到表格
    void displayDataInTable(const QList<QVariantMap> &dataList);
    // 绘制柱状图
    void drawBarChart(const QList<QVariantMap> &dataList);
};

#endif // HISTORYDATAPAGE_H
