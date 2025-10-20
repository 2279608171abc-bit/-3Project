#ifndef ADMIN_USERDAO_H
#define ADMIN_USERDAO_H

#include <QObject>
#include <QWidget>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include "userdatamenu.h"

class Admin_UserDao
{
public:
    Admin_UserDao();
    ~Admin_UserDao();
    
    // 打开数据库并返回 QSqlTableModel
    QSqlTableModel* openUserTable(QWidget *parent = nullptr);
    
    // 获取数据库连接
    QSqlDatabase getDatabase();
    
private:
    UserDataMenu *userdatamenu;
    QSqlDatabase database;
};

#endif // ADMIN_USERDAO_H
