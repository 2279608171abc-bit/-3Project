#include "userdao.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include "passwordhelper.h"

UserDao::UserDao()
{
    userdatamenu = new UserDataMenu();
}

UserDao::~UserDao()
{
    delete userdatamenu;
}

// 查询用户信息
QMap<QString, QString> UserDao::getUserInfo(const QString &username)
{
    QMap<QString, QString> userInfo;
    
    // 打开数据库
    database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        qDebug() << "数据库连接失败！";
        return userInfo;
    }
    
    QSqlQuery query(database);
    QString sqlQuery = QString("SELECT username, password, email, phone, nickname, role FROM users WHERE username = '%1'").arg(username);
    
    if(query.exec(sqlQuery) && query.next()){
        userInfo["username"] = query.value(0).toString();
        userInfo["password"] = query.value(1).toString();
        userInfo["email"] = query.value(2).toString();
        userInfo["phone"] = query.value(3).toString();
        userInfo["nickname"] = query.value(4).toString();  // 添加nickname
        userInfo["role"] = query.value(5).toString();
        qDebug() << "用户信息查询成功";
    } else {
        qDebug() << "用户信息查询失败：" << query.lastError().text();
    }
    
    return userInfo;
}

// 修改用户信息（邮箱、手机号、昵称、角色）
bool UserDao::updateUserInfo(const QString &username, const QString &email, const QString &phone, const QString &nickname, const QString &role)
{
    // 打开数据库
    database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        qDebug() << "数据库连接失败！";
        return false;
    }
    
    QSqlQuery query(database);
    QString sqlQuery = QString("UPDATE users SET email = '%1', phone = '%2', nickname = '%3', role = '%4' WHERE username = '%5'")
                           .arg(email)
                           .arg(phone)
                           .arg(nickname)
                           .arg(role)
                           .arg(username);
    
    if(query.exec(sqlQuery)){
        qDebug() << "用户信息修改成功";
        return true;
    } else {
        qDebug() << "用户信息修改失败：" << query.lastError().text();
        return false;
    }
}

// 修改密码
bool UserDao::updatePassword(const QString &username, const QString &oldPassword, const QString &newPassword)
{
    // 打开数据库
    database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        qDebug() << "数据库连接失败！";
        return false;
    }
    
    // 首先验证原密码是否正确
    QSqlQuery query(database);
    QString sqlQuery = QString("SELECT password FROM users WHERE username = '%1'").arg(username);
    
    if(query.exec(sqlQuery) && query.next()){
        QString dbHashedPassword = query.value(0).toString();
        
        // 使用 PasswordHelper 验证原密码
        if(!PasswordHelper::verifyPassword(oldPassword, dbHashedPassword)){
            qDebug() << "原密码错误！";
            return false;
        }
    } else {
        qDebug() << "查询用户失败：" << query.lastError().text();
        return false;
    }
    
    // 加密新密码
    QString newHashedPassword = PasswordHelper::hashPassword(newPassword);
    
    // 更新密码（保存加密后的新密码）
    sqlQuery = QString("UPDATE users SET password = '%1' WHERE username = '%2'")
                   .arg(newHashedPassword)
                   .arg(username);
    
    if(query.exec(sqlQuery)){
        qDebug() << "密码修改成功";
        return true;
    } else {
        qDebug() << "密码修改失败：" << query.lastError().text();
        return false;
    }
}
