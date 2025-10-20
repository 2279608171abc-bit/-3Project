#ifndef LOGIN_BAR_H
#define LOGIN_BAR_H
#include "userdatamenu.h"
#include <QWidget>
#include <QTimer>
namespace Ui {
class login_bar;
}

class login_bar : public QWidget
{
    Q_OBJECT

public:
    explicit login_bar(QWidget *parent = nullptr);
    ~login_bar();
    // 封装的登录函数
    bool login(const QString &username, const QString &password);
signals:
  void loginFail(QString msg);
  void clearMsg();
  void loginSucess(QString role, QString username);  // 添加两个参数

private slots:
    void on_pushButton_login_clicked();

    void on_pushButton_register_clicked();

private:
    Ui::login_bar *ui;
     QTimer *timer;
     UserDataMenu *userdatamenu;
};

#endif // LOGIN_BAR_H
