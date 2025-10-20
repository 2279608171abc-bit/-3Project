#ifndef USERDAO_H
#define USERDAO_H

#include <QSqlDatabase>
#include <QMap>
#include <QString>
#include "userdatamenu.h"

class UserDao
{
public:
    UserDao();
    ~UserDao();
    
    // 查询用户信息
    QMap<QString, QString> getUserInfo(const QString &username);
    
    // 修改用户信息（邮箱、手机号、昵称、角色）
    bool updateUserInfo(const QString &username, const QString &email, const QString &phone, const QString &nickname, const QString &role);
    
    // 修改密码
    bool updatePassword(const QString &username, const QString &oldPassword, const QString &newPassword);
    
private:
    UserDataMenu *userdatamenu;
    QSqlDatabase database;
};

#endif // USERDAO_H
