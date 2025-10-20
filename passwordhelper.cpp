#include "passwordhelper.h"

QString PasswordHelper::hashPassword(const QString &plainPassword)
{
    // 使用SHA256算法对密码进行哈希
    QByteArray passwordData = plainPassword.toUtf8();
    QByteArray hash = QCryptographicHash::hash(passwordData, QCryptographicHash::Sha256);
    
    // 转换为十六进制字符串
    QString hashedPassword = hash.toHex();
    
    return hashedPassword;
}

bool PasswordHelper::verifyPassword(const QString &plainPassword, const QString &hashedPassword)
{
    // 将输入的明文密码加密后与数据库中的哈希值比较
    QString inputHash = hashPassword(plainPassword);
    
    return inputHash == hashedPassword;
}


