#include "viewpersonalinformation.h"
#include "ui_viewpersonalinformation.h"
#include <QMessageBox>

ViewPersonalInformation::ViewPersonalInformation(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ViewPersonalInformation)
{
    ui->setupUi(this);
    
    // 初始化数据访问对象
    userDao = new UserDao();
    
    // 设置窗口标题
    this->setWindowTitle("个人信息查看");
}

ViewPersonalInformation::~ViewPersonalInformation()
{
    delete ui;
    delete userDao;
}

void ViewPersonalInformation::setUsername(const QString &username)
{
    currentUsername = username;
    loadUserInfo();
}

void ViewPersonalInformation::loadUserInfo()
{
    // 从数据库获取用户信息
    QMap<QString, QString> userInfo = userDao->getUserInfo(currentUsername);
    
    if(userInfo.isEmpty()){
        QMessageBox::critical(this, "错误", "无法加载用户信息！");
        return;
    }
    
    // 显示用户信息
    ui->label_username_2->setText(userInfo["username"]);
    ui->label_pwd_2->setText("******");  // 不显示密码哈希值（安全性）
    ui->label_email_2->setText(userInfo["email"]);
    ui->label_phone_2->setText(userInfo["phone"]);
    // 注意：如果UI中有label_nickname_2控件，取消下面这行的注释
    // ui->label_nickname_2->setText(userInfo["nickname"].isEmpty() ? "未设置" : userInfo["nickname"]);
    ui->label_role_2->setText(userInfo["role"]);
}

void ViewPersonalInformation::on_pushButton_confirm_clicked()
{
    // 关闭窗口
    this->close();
}
