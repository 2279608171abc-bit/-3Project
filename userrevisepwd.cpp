#include "userrevisepwd.h"
#include "ui_userrevisepwd.h"
#include <QMessageBox>
#include "loghelper.h"

UserRevisePwd::UserRevisePwd(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UserRevisePwd)
{
    ui->setupUi(this);
    
    // 初始化数据访问对象
    userDao = new UserDao();
    
    // 设置窗口标题
    this->setWindowTitle("修改密码");
    
    // 设置密码输入框为密码模式
    ui->lineEdit->setEchoMode(QLineEdit::Password);
    ui->lineEdit_2->setEchoMode(QLineEdit::Password);
}

UserRevisePwd::~UserRevisePwd()
{
    delete ui;
    delete userDao;
}

void UserRevisePwd::setUsername(const QString &username)
{
    currentUsername = username;
}

void UserRevisePwd::on_pushButton_confirm_clicked()
{
    // 获取输入的数据
    QString oldPassword = ui->lineEdit->text().trimmed();
    QString newPassword = ui->lineEdit_2->text().trimmed();
    
    // 验证输入
    if(oldPassword.isEmpty() || newPassword.isEmpty()){
        QMessageBox::warning(this, "警告", "原密码和新密码不能为空！");
        return;
    }
    
    // 检查新旧密码是否相同
    if(oldPassword == newPassword){
        QMessageBox::warning(this, "警告", "新密码不能与原密码相同！");
        return;
    }
    
    // 更新密码
    if(userDao->updatePassword(currentUsername, oldPassword, newPassword)){
        QMessageBox::information(this, "成功", "密码修改成功！");
        
        // 记录密码修改日志
        LogHelper::logOperation("用户修改密码：" + currentUsername);
        
        this->close();
    } else {
        QMessageBox::critical(this, "错误", "密码修改失败！\n请检查原密码是否正确。");
        
        // 记录失败日志
        LogHelper::logOperation("用户修改密码失败（原密码错误）：" + currentUsername);
        
        // 清空输入框
        ui->lineEdit->clear();
        ui->lineEdit_2->clear();
        ui->lineEdit->setFocus();
    }
}

void UserRevisePwd::on_pushButton__cancel_clicked()
{
    // 取消修改，关闭窗口
    this->close();
}
