#ifndef PASSWORDHELPER_H
#define PASSWORDHELPER_H

#include <QString>
#include <QCryptographicHash>

/**
 * @brief 密码加密工具类
 * 
 * 提供密码的SHA256加密功能，确保密码安全存储
 */
class PasswordHelper
{
public:
    /**
     * @brief 使用SHA256算法加密密码
     * @param plainPassword 明文密码
     * @return 加密后的哈希值（64位十六进制字符串）
     */
    static QString hashPassword(const QString &plainPassword);
    
    /**
     * @brief 验证密码
     * @param plainPassword 用户输入的明文密码
     * @param hashedPassword 数据库中存储的哈希密码
     * @return 密码是否匹配
     */
    static bool verifyPassword(const QString &plainPassword, const QString &hashedPassword);
};

#endif // PASSWORDHELPER_H


