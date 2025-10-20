#include "datamonitorpage.h"
#include "ui_datamonitorpage.h"

DataMonitorPage::DataMonitorPage(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::DataMonitorPage)
{
    ui->setupUi(this);
    this->setWindowTitle("数据监控平台");
}

DataMonitorPage::~DataMonitorPage()
{
    delete ui;
}

// 实时监控按钮
void DataMonitorPage::on_pushButton_Realtime_clicked()
{
    RealtimeMonitorPage *realtimePage = new RealtimeMonitorPage();
    realtimePage->setAttribute(Qt::WA_DeleteOnClose);
    realtimePage->setWindowFlags(Qt::Window);
    realtimePage->showMaximized();  // 最大化显示
    realtimePage->raise();
    realtimePage->activateWindow();
}

// 串口模拟器按钮
void DataMonitorPage::on_pushButton_Serial_clicked()
{
    serialSimulatorData *serialPage = new serialSimulatorData();
    serialPage->setAttribute(Qt::WA_DeleteOnClose);
    serialPage->setWindowFlags(Qt::Window);
    serialPage->show();
    serialPage->raise();
    serialPage->activateWindow();
}

// 历史数据按钮
void DataMonitorPage::on_pushButton_History_clicked()
{
    HistoryDataPage *historyPage = new HistoryDataPage();
    historyPage->setAttribute(Qt::WA_DeleteOnClose);
    historyPage->setWindowFlags(Qt::Window);
    historyPage->showMaximized();  // 最大化显示
    historyPage->raise();
    historyPage->activateWindow();
}
