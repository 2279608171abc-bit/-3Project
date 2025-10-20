#ifndef USERREVISEINFO_H
#define USERREVISEINFO_H

#include <QWidget>
#include "userdao.h"

namespace Ui {
class UserReviseInfo;
}

class UserReviseInfo : public QWidget
{
    Q_OBJECT

public:
    explicit UserReviseInfo(QWidget *parent = nullptr);
    ~UserReviseInfo();
    
    // 设置用户名并加载用户信息
    void setUsername(const QString &username);

private slots:
    void on_pushButton_save_clicked();

    void on_pushButton_cancel_clicked();

private:
    Ui::UserReviseInfo *ui;
    UserDao *userDao;
    QString currentUsername;
    QString currentUserRole;  // 存储当前用户角色
    
    // 加载用户信息
    void loadUserInfo();
};

#endif // USERREVISEINFO_H
