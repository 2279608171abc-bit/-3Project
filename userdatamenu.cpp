#include "userdatamenu.h"
#include <QDebug>
#include <QSqlError>
UserDataMenu::UserDataMenu()
{

}

QSqlDatabase UserDataMenu::openDataBase()
{
    // 检查是否已经存在连接
    if(QSqlDatabase::contains("qt_sql_default_connection")){
        QSqlDatabase database = QSqlDatabase::database("qt_sql_default_connection");
        if(database.isOpen()){
            return database;
        }
    }
    
    // 创建新连接
    QSqlDatabase database = QSqlDatabase::addDatabase("QSQLITE");
    database.setDatabaseName("E:/sqlite/Test_backup.db");  // 使用已迁移的备份数据库
    
    if(database.open()){
        qDebug() << "数据库连接成功";
    } else {
        qDebug() << "数据库连接失败：" << database.lastError().text();
    }
    
    return database;
}


