#ifndef USERREVISEPWD_H
#define USERREVISEPWD_H

#include <QWidget>
#include "userdao.h"

namespace Ui {
class UserRevisePwd;
}

class UserRevisePwd : public QWidget
{
    Q_OBJECT

public:
    explicit UserRevisePwd(QWidget *parent = nullptr);
    ~UserRevisePwd();
    
    // 设置用户名
    void setUsername(const QString &username);

private slots:
    void on_pushButton_confirm_clicked();

    void on_pushButton__cancel_clicked();

private:
    Ui::UserRevisePwd *ui;
    UserDao *userDao;
    QString currentUsername;
};

#endif // USERREVISEPWD_H
