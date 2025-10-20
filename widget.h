#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "login_bar.h"
#include "useroperationinterface.h"
#include "adminoperationinterface.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_pushButton_close_clicked();
    void on_pushButton_Max_clicked();
    void on_pushButton_Min_clicked();

    // 处理登录成功的槽函数
    void onLoginSuccess(QString role, QString username);
    // 处理登录失败的槽函数
    void onLoginFail(QString msg);
    // 清除消息
    void onClearMsg();

private:
    Ui::Widget *ui;
    login_bar* loginbar;
    UserOperationInterface* userInterface;
    AdminOperationInterface* adminInterface;
};

#endif // WIDGET_H
