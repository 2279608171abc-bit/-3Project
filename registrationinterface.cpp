#include "registrationinterface.h"
#include "ui_registrationinterface.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include "loghelper.h"
#include "passwordhelper.h"

RegistrationInterface::RegistrationInterface(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RegistrationInterface)
{
    ui->setupUi(this);
    
    // 初始化数据库管理对象
    userdatamenu = new UserDataMenu();
    
    // 设置密码输入框为密码模式
    ui->lineEdit_password->setEchoMode(QLineEdit::Password);
    ui->lineEdit_password_confirm->setEchoMode(QLineEdit::Password);
    
    // 设置默认角色为 user
    ui->comboBox_role->setCurrentIndex(1);
}

RegistrationInterface::~RegistrationInterface()
{
    delete ui;
    delete userdatamenu;
}

void RegistrationInterface::on_pushButton_clicked()
{
    // 验证输入
    if(!validateInput()){
        QMessageBox::warning(this, "警告", "信息不能为空！");
        return;
    }
    
    // 获取输入的数据
    QString username = ui->lineEdit_username->text().trimmed();
    QString password = ui->lineEdit_password->text().trimmed();
    QString passwordConfirm = ui->lineEdit_password_confirm->text().trimmed();
    QString email = ui->lineEdit_email->text().trimmed();
    QString phone = ui->lineEdit_phone->text().trimmed();
    QString role = ui->comboBox_role->currentText();
    
    // 检查两次密码是否一致
    if(password != passwordConfirm){
        QMessageBox::warning(this, "警告", "密码输入不一致，请重新输入！");
        ui->lineEdit_password->clear();
        ui->lineEdit_password_confirm->clear();
        ui->lineEdit_password->setFocus();
        return;
    }
    
    // 检查唯一性
    if(!checkUniqueness(username, password, email)){
        return;  // 错误消息已在 checkUniqueness 中显示
    }
    
    // 插入用户数据
    if(insertUser(username, password, email, phone, role)){
        QMessageBox::information(this, "成功", "注册成功！");
        // 清空输入框
        ui->lineEdit_username->clear();
        ui->lineEdit_password->clear();
        ui->lineEdit_password_confirm->clear();
        ui->lineEdit_email->clear();
        ui->lineEdit_phone->clear();
        ui->comboBox_role->setCurrentIndex(1);
        // 关闭注册窗口
        this->close();
    }
}

bool RegistrationInterface::validateInput()
{
    // 检查所有必填字段是否为空
    if(ui->lineEdit_username->text().trimmed().isEmpty() ||
       ui->lineEdit_password->text().trimmed().isEmpty() ||
       ui->lineEdit_password_confirm->text().trimmed().isEmpty() ||
       ui->lineEdit_email->text().trimmed().isEmpty() ||
       ui->lineEdit_phone->text().trimmed().isEmpty()){
        return false;
    }
    return true;
}

bool RegistrationInterface::checkUniqueness(const QString &username, const QString &password, const QString &email)
{
    // 打开数据库
    QSqlDatabase database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        QMessageBox::critical(this, "错误", "数据库连接失败！");
        return false;
    }
    
    QSqlQuery query(database);
    
    // 检查用户名是否已存在
    QString sqlQuery = QString("SELECT username FROM users WHERE username = '%1'").arg(username);
    if(query.exec(sqlQuery) && query.next()){
        QMessageBox::warning(this, "警告", "该用户名已存在，请选择其他用户名！");
        return false;
    }
    
    // 注意：已移除密码唯一性检查，因为：
    // 1. 密码唯一性限制不合理（不同用户可以使用相同密码）
    // 2. SHA256加密后，相同密码会产生相同哈希值，但这不应限制用户选择
    
    // 检查邮箱是否已存在
    sqlQuery = QString("SELECT email FROM users WHERE email = '%1'").arg(email);
    if(query.exec(sqlQuery) && query.next()){
        QMessageBox::warning(this, "警告", "该邮箱已被注册，请使用其他邮箱！");
        return false;
    }
    
    return true;
}

bool RegistrationInterface::insertUser(const QString &username, const QString &password, const QString &email, const QString &phone, const QString &role)
{
    // 打开数据库
    QSqlDatabase database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        QMessageBox::critical(this, "错误", "数据库连接失败！");
        return false;
    }
    
    // 使用 SHA256 加密密码
    QString hashedPassword = PasswordHelper::hashPassword(password);
    
    QSqlQuery query(database);
    
    // 插入新用户数据（user_id 自动递增，密码已加密）
    QString sqlQuery = QString("INSERT INTO users (username, password, email, phone, role) VALUES ('%1', '%2', '%3', '%4', '%5')")
                           .arg(username)
                           .arg(hashedPassword)  // 保存加密后的密码
                           .arg(email)
                           .arg(phone)
                           .arg(role);
    
    if(!query.exec(sqlQuery)){
        qDebug() << "插入失败：" << query.lastError().text();
        qDebug() << "执行的SQL：" << sqlQuery;
        QMessageBox::critical(this, "错误", "注册失败，请重试！");
        LogHelper::logException("用户注册失败：" + query.lastError().text());
        return false;
    }
    
    // 获取新插入用户的ID
    int newUserId = query.lastInsertId().toInt();
    
    // 记录注册日志
    LogHelper::logOperation("新用户注册成功：" + username + " (角色:" + role + ")", newUserId);
    
    return true;
}
