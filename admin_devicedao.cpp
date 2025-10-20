#include "admin_devicedao.h"
#include <QDebug>
#include <QSqlError>

Admin_DeviceDao::Admin_DeviceDao()
{
    userdatamenu = new UserDataMenu();
}

Admin_DeviceDao::~Admin_DeviceDao()
{
    delete userdatamenu;
}

QSqlTableModel* Admin_DeviceDao::openDeviceTable(QWidget *parent)
{
    // 打开数据库
    database = userdatamenu->openDataBase();
    
    if(!database.isOpen()){
        qDebug() << "数据库连接失败！";
        return nullptr;
    }
    
    qDebug() << "数据库连接成功";
    
    // 创建 QSqlTableModel
    QSqlTableModel *sqlModel = new QSqlTableModel(parent, database);
    sqlModel->setTable("devices");
    
    // 执行查询
    if(!sqlModel->select()){
        qDebug() << "查询失败：" << sqlModel->lastError().text();
        delete sqlModel;
        return nullptr;
    }
    
    // 设置编辑策略为手动提交
    sqlModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    
    return sqlModel;
}

QSqlDatabase Admin_DeviceDao::getDatabase()
{
    return database;
}
