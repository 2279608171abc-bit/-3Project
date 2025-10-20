#include "login_bar.h"
#include "ui_login_bar.h"
#include <QIcon>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include "userdatamenu.h"
#include "registrationinterface.h"
#include "loghelper.h"
#include "passwordhelper.h"

login_bar::login_bar(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::login_bar)
{
    ui->setupUi(this);
    //放头像
    ui->label->setPixmap(QPixmap(":/image/3.png"));
    //照片自适应容器大小
    ui->label->setScaledContents(true);

    ui->lineEdit_admin->addAction(QIcon(":/image/admin.png"),QLineEdit::LeadingPosition);
    ui->lineEdit_pwd->addAction(QIcon(":/image/pwd.png"),QLineEdit::LeadingPosition);
    
    // 设置密码输入框为密码模式（显示小黑点）
    ui->lineEdit_pwd->setEchoMode(QLineEdit::Password);

    timer = new QTimer;//初始化定时器
    connect(timer,&QTimer::timeout,this,[=](){
        emit clearMsg();//给主窗口发送清除信号
    });

    // 初始化 userdatamenu（重要！）
    userdatamenu = new UserDataMenu();
}

login_bar::~login_bar()
{
    delete ui;
    delete timer;          // 释放内存
    delete userdatamenu;   // 释放内存
}

bool login_bar::login(const QString &username, const QString &password)
{
    // 打开数据库
    QSqlDatabase database = userdatamenu->openDataBase();

    if(!database.isOpen()){
        emit loginFail("数据库连接失败！");
        return false;
    }

    // 查询用户信息（包含user_id用于日志记录）
    QSqlQuery query(database);
    
    // 方案1：尝试带引号的列名（如果表中列名就是带引号的）
    QString sqlQuery = QString("SELECT \"user_id\", \"username\", \"password\", \"role\" FROM users WHERE \"username\" = '%1'").arg(username);
    
    if(!query.exec(sqlQuery)){
        qDebug() << "查询失败（方案1）：" << query.lastError().text();
        
        // 方案2：尝试不带引号的列名
        sqlQuery = QString("SELECT user_id, username, password, role FROM users WHERE username = '%1'").arg(username);
        
        if(!query.exec(sqlQuery)){
            qDebug() << "查询失败（方案2）：" << query.lastError().text();
            qDebug() << "执行的SQL：" << sqlQuery;
            emit loginFail("查询失败！");
            LogHelper::logException("用户登录查询失败：" + query.lastError().text());
            return false;
        }
    }

    // 检查用户是否存在
    if(!query.next()){
        emit loginFail("用户名不存在！");
        LogHelper::logOperation("登录失败：用户名不存在 (" + username + ")");
        return false;
    }

    // 验证密码（使用列索引更可靠）
    int userId = query.value(0).toInt();         // user_id 是第1列（索引0）
    QString dbPassword = query.value(2).toString();  // password 是第3列（索引2）
    QString role = query.value(3).toString();        // role 是第4列（索引3）

    // 使用 PasswordHelper 验证密码（支持SHA256加密）
    if(!PasswordHelper::verifyPassword(password, dbPassword)){
        emit loginFail("密码错误！");
        LogHelper::logOperation("登录失败：密码错误 (" + username + ")", userId);
        return false;
    }

    // 登录成功，发送信号
    emit loginSucess(role, username);
    
    // 记录登录成功日志
    if(role == "admin"){
        LogHelper::logOperation("管理员登录成功：" + username, userId);
    } else {
        LogHelper::logOperation("用户登录成功：" + username, userId);
    }
    
    return true;
}

void login_bar::on_pushButton_login_clicked()
{
    QString admin = ui->lineEdit_admin->text();
    QString pwd = ui->lineEdit_pwd->text();

    // 添加输入验证
    if(admin.isEmpty() || pwd.isEmpty()){
        emit loginFail("用户名或密码不能为空！");
        return;
    }

    login(admin, pwd);
}

void login_bar::on_pushButton_register_clicked()
{
    // 创建注册界面并显示
    RegistrationInterface *regInterface = new RegistrationInterface();
    regInterface->setAttribute(Qt::WA_DeleteOnClose); // 关闭时自动删除
    regInterface->show();
}
