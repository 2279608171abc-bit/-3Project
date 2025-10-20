#include "userreviseinfo.h"
#include "ui_userreviseinfo.h"
#include <QMessageBox>
#include "loghelper.h"

UserReviseInfo::UserReviseInfo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UserReviseInfo)
{
    ui->setupUi(this);
    
    // 初始化数据访问对象
    userDao = new UserDao();
    
    // 设置窗口标题
    this->setWindowTitle("修改个人信息");
}

UserReviseInfo::~UserReviseInfo()
{
    delete ui;
    delete userDao;
}

void UserReviseInfo::setUsername(const QString &username)
{
    currentUsername = username;
    loadUserInfo();
}

void UserReviseInfo::loadUserInfo()
{
    // 从数据库获取用户信息
    QMap<QString, QString> userInfo = userDao->getUserInfo(currentUsername);
    
    if(userInfo.isEmpty()){
        QMessageBox::critical(this, "错误", "无法加载用户信息！");
        return;
    }
    
    // 保存当前用户角色
    currentUserRole = userInfo["role"];
    
    // 填充输入框
    ui->lineEdit_email->setText(userInfo["email"]);
    ui->lineEdit_phone->setText(userInfo["phone"]);
    // 注意：如果UI中有lineEdit_nickname控件，取消下面这行的注释
    // ui->lineEdit_nickname->setText(userInfo["nickname"]);
    
    // 设置角色选择框
    if(currentUserRole == "admin"){
        ui->comboBox_role->setCurrentIndex(0);
        ui->comboBox_role->setEnabled(true);  // 管理员可以修改角色
    } else {
        ui->comboBox_role->setCurrentIndex(1);
        ui->comboBox_role->setEnabled(false);  // 普通用户不能修改角色（安全性要求）
    }
}

void UserReviseInfo::on_pushButton_save_clicked()
{
    // 获取输入的数据
    QString email = ui->lineEdit_email->text().trimmed();
    QString phone = ui->lineEdit_phone->text().trimmed();
    QString nickname = "";  // 如果UI中有lineEdit_nickname，使用: ui->lineEdit_nickname->text().trimmed()
    QString role = ui->comboBox_role->currentText();
    
    // 验证输入
    if(email.isEmpty() || phone.isEmpty()){
        QMessageBox::warning(this, "警告", "邮箱和手机号不能为空！");
        return;
    }
    
    // 安全性检查：普通用户不能修改角色（防止绕过前端禁用）
    if(currentUserRole == "user" && role != currentUserRole){
        QMessageBox::warning(this, "权限不足", "普通用户不能修改自己的角色！");
        LogHelper::logOperation("安全警告：用户" + currentUsername + "尝试修改角色");
        return;
    }
    
    // 更新用户信息（包含nickname）
    if(userDao->updateUserInfo(currentUsername, email, phone, nickname, role)){
        QMessageBox::information(this, "成功", "个人信息修改成功！");
        
        // 记录修改信息日志
        LogHelper::logOperation("用户修改个人信息：" + currentUsername);
        
        this->close();
    } else {
        QMessageBox::critical(this, "错误", "个人信息修改失败，请重试！");
        LogHelper::logException("用户修改个人信息失败：" + currentUsername);
    }
}

void UserReviseInfo::on_pushButton_cancel_clicked()
{
    // 取消修改，关闭窗口
    this->close();
}
