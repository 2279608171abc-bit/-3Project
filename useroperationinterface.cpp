#include "useroperationinterface.h"
#include "ui_useroperationinterface.h"
#include "viewpersonalinformation.h"
#include "userreviseinfo.h"
#include "userrevisepwd.h"

UserOperationInterface::UserOperationInterface(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UserOperationInterface)
{
    ui->setupUi(this);
    this->setWindowTitle("用户操作界面");

    // 设置欢迎信息的初始文本
    ui->label_welcome->setText("欢迎来到用户操作界面");
    ui->label_welcome->setAlignment(Qt::AlignCenter);

    // 设置字体样式（可选）
    QFont welcomeFont = ui->label_welcome->font();
    welcomeFont.setPointSize(16);
    welcomeFont.setBold(true);
    ui->label_welcome->setFont(welcomeFont);

    // 初始化用户名标签
    ui->label_username->setText("当前用户：未登录");
    ui->label_username->setAlignment(Qt::AlignCenter);

    QFont usernameFont = ui->label_username->font();
    usernameFont.setPointSize(12);
    ui->label_username->setFont(usernameFont);
}

UserOperationInterface::~UserOperationInterface()
{
    delete ui;
}

void UserOperationInterface::setUserInfo(const QString &username)
{
    currentUsername = username;
    // 在界面上显示用户名
    ui->label_username->setText("当前用户：" + username);

    // 也可以在欢迎信息中加上用户名
    ui->label_welcome->setText("欢迎您，" + username + "！");
}

void UserOperationInterface::on_pushButton_viewinfo_clicked()
{
    // 创建并显示个人信息查看界面
    ViewPersonalInformation *viewInfo = new ViewPersonalInformation();
    viewInfo->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    viewInfo->setUsername(currentUsername);        // 设置当前用户名
    viewInfo->show();
}

void UserOperationInterface::on_pushButton_reviseinfo_clicked()
{
    // 创建并显示个人信息修改界面
    UserReviseInfo *reviseInfo = new UserReviseInfo();
    reviseInfo->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    reviseInfo->setUsername(currentUsername);        // 设置当前用户名
    reviseInfo->show();
}

void UserOperationInterface::on_pushButton_revisepwd_clicked()
{
    // 创建并显示修改密码界面
    UserRevisePwd *revisePwd = new UserRevisePwd();
    revisePwd->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    revisePwd->setUsername(currentUsername);        // 设置当前用户名
    revisePwd->show();
}
