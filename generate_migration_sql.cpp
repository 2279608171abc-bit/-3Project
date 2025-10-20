/**
 * 密码迁移SQL生成工具
 * 编译运行此程序以生成正确的密码迁移SQL
 * 
 * 编译命令（需要Qt环境）：
 * qmake -project
 * qmake
 * make
 */

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDebug>
#include <iostream>

QString hashPassword(const QString &plainPassword)
{
    QByteArray passwordData = plainPassword.toUtf8();
    QByteArray hash = QCryptographicHash::hash(passwordData, QCryptographicHash::Sha256);
    return hash.toHex();
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    
    // 用户数据：用户名 -> 明文密码
    QMap<QString, QString> users;
    users["jack"] = "jack123";
    users["mike"] = "mike123";
    users["rose"] = "rose123";
    users["durant"] = "durant123";
    users["kevin"] = "kevin123";
    users["harden"] = "harden123";
    users["frank"] = "frank123";
    users["james"] = "james123";
    
    qDebug() << "-- 密码迁移SQL（复制以下内容到 database_migration.sql）:";
    qDebug() << "";
    
    for(auto it = users.begin(); it != users.end(); ++it)
    {
        QString username = it.key();
        QString plainPassword = it.value();
        QString hashedPassword = hashPassword(plainPassword);
        
        qDebug().noquote() << QString("-- %1 / %2 -> SHA256").arg(username).arg(plainPassword);
        qDebug().noquote() << QString("UPDATE users SET password = '%1' WHERE username = '%2';")
                              .arg(hashedPassword).arg(username);
        qDebug() << "";
    }
    
    qDebug() << "-- 完成！";
    
    return 0;
}


