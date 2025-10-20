#include "widget.h"
#include "ui_widget.h"
#include <QVBoxLayout>
#include <QMessageBox>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    //对表头的文字居中(可以样式对label的文字居中)
    ui->label->setAlignment(Qt::AlignCenter);

    //用户登录
    loginbar = new login_bar(this);
    ui->horizontalLayout_login->addWidget(loginbar);

    // 创建操作界面实例（但不显示）
    userInterface = new UserOperationInterface();
    adminInterface = new AdminOperationInterface();

    // 连接登录信号
    connect(loginbar, &login_bar::loginSucess, this, &Widget::onLoginSuccess);
    connect(loginbar, &login_bar::loginFail, this, &Widget::onLoginFail);
    connect(loginbar, &login_bar::clearMsg, this, &Widget::onClearMsg);
}

Widget::~Widget()
{
    delete ui;
    if(userInterface) delete userInterface;
    if(adminInterface) delete adminInterface;
}

void Widget::onLoginSuccess(QString role, QString username)
{
    // 关闭登录窗口（主窗口）
    this->close();

    // 根据角色显示不同的界面
    if(role == "admin"){
        adminInterface->setAdminInfo(username);
        adminInterface->show();
    } else if(role == "user"){
        userInterface->setUserInfo(username);
        userInterface->show();
    }
}

void Widget::onLoginFail(QString msg)
{
    // 显示错误消息
    QMessageBox::warning(this, "登录失败", msg);
}

void Widget::onClearMsg()
{
    // 清除消息的逻辑
    // 可以在这里清除状态栏或其他消息显示区域
}

void Widget::on_pushButton_close_clicked()
{
    int state = QMessageBox::question(this,"询问","确定关闭窗口吗？",QMessageBox::Yes|QMessageBox::No);
    if(state == QMessageBox::Yes){
        this->close();
    }
}

void Widget::on_pushButton_Max_clicked()
{
    if(this->isMaximized()){
        this->showNormal();
    }else{
        this->showMaximized();
    }
}

void Widget::on_pushButton_Min_clicked()
{
    this->showMinimized();
}
