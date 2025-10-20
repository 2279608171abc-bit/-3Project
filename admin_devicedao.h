#ifndef ADMIN_DEVICEDAO_H
#define ADMIN_DEVICEDAO_H

#include <QObject>
#include <QWidget>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include "userdatamenu.h"

class Admin_DeviceDao
{
public:
    Admin_DeviceDao();
    ~Admin_DeviceDao();
    
    // 打开数据库并返回 QSqlTableModel
    QSqlTableModel* openDeviceTable(QWidget *parent = nullptr);
    
    // 获取数据库连接
    QSqlDatabase getDatabase();
    
private:
    UserDataMenu *userdatamenu;
    QSqlDatabase database;
};

#endif // ADMIN_DEVICEDAO_H
