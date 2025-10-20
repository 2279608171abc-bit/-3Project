#include "adminoperationinterface.h"
#include "ui_adminoperationinterface.h"
#include "admin_userpage.h"
#include "admin_devicepage.h"

AdminOperationInterface::AdminOperationInterface(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AdminOperationInterface)
{
    ui->setupUi(this);
    this->setWindowTitle("管理员操作界面");

    // 设置欢迎信息的初始文本
    ui->label_welcome->setText("欢迎来到管理员操作界面");
    ui->label_welcome->setAlignment(Qt::AlignCenter);

    // 设置字体样式（可选）
    QFont welcomeFont = ui->label_welcome->font();
    welcomeFont.setPointSize(16);
    welcomeFont.setBold(true);
    ui->label_welcome->setFont(welcomeFont);

    // 初始化管理员名标签
    ui->label_adminname->setText("当前管理员：未登录");
    ui->label_adminname->setAlignment(Qt::AlignCenter);

    QFont adminnameFont = ui->label_adminname->font();
    adminnameFont.setPointSize(12);
    ui->label_adminname->setFont(adminnameFont);
}

AdminOperationInterface::~AdminOperationInterface()
{
    delete ui;
}

void AdminOperationInterface::setAdminInfo(const QString &username)
{
    currentUsername = username;
    // 在界面上显示管理员名
    ui->label_adminname->setText("当前管理员：" + username);

    // 也可以在欢迎信息中加上管理员名
    ui->label_welcome->setText("欢迎您，管理员 " + username + "！");
}


void AdminOperationInterface::on_pushButton_user_clicked()
{
    // 创建并显示用户管理界面
    admin_userpage *userPage = new admin_userpage();
    userPage->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    userPage->show();
}

void AdminOperationInterface::on_pushButton_user_2_clicked()
{
    // 创建并显示设备管理界面
    admin_devicepage *devicePage = new admin_devicepage();
    devicePage->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    devicePage->show();
}



void AdminOperationInterface::on_pushButton_dataMonitor_clicked()
{
    // 创建并显示数据监控界面
    DataMonitorPage *dataMonitorPage = new DataMonitorPage();
    dataMonitorPage->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    dataMonitorPage->setWindowFlags(Qt::Window);  // 设置为独立窗口
    dataMonitorPage->show();
    dataMonitorPage->raise();  // 提升到最前
    dataMonitorPage->activateWindow();  // 激活窗口
}

void AdminOperationInterface::on_pushButton_alert_clicked()
{
    // 创建并显示告警管理界面
    AlertManager *alertPage = new AlertManager();
    alertPage->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    alertPage->setWindowFlags(Qt::Window);  // 设置为独立窗口
    alertPage->show();
    alertPage->raise();  // 提升到最前
    alertPage->activateWindow();  // 激活窗口
}

void AdminOperationInterface::on_pushButton_log_clicked()
{
    // 创建并显示日志管理界面
    LogManager *logPage = new LogManager();
    logPage->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    logPage->setWindowFlags(Qt::Window);  // 设置为独立窗口
    logPage->show();
    logPage->raise();  // 提升到最前
    logPage->activateWindow();  // 激活窗口
}
