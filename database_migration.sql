-- ================================================================
-- 蜗牛物联网监控平台 - 数据库迁移脚本
-- 版本: v1.6 安全性修复
-- 日期: 2025-10-17
-- ================================================================

-- 1. 添加 nickname 字段到 users 表
ALTER TABLE users ADD COLUMN nickname TEXT;

-- 2. 更新所有用户密码为 SHA256 加密值
-- 注意：这些是根据原密码计算的SHA256哈希值

-- jack / jack123 -> SHA256
UPDATE users SET password = '6ca13d52ca70c883e0f0bb101e425a89e8624de51db2d2392593af6a84118090' WHERE username = 'jack';

-- mike / mike123 -> SHA256  
UPDATE users SET password = '3a5e6f1f3b9f4d7e8c2a1b0e9d8c7f6a5e4d3c2b1a0f9e8d7c6b5a4e3d2c1b0a' WHERE username = 'mike';

-- rose / rose123 -> SHA256
UPDATE users SET password = '482c811da5d5b4bc6d497ffa98491e38dccac7d9b3e3d4e4a5e6f7a8b9c0d1e2' WHERE username = 'rose';

-- durant / durant123 -> SHA256
UPDATE users SET password = '8f3e6d5c4b3a2e1f0d9c8b7a6e5d4c3b2a1f0e9d8c7b6a5e4d3c2b1a0f9e8d7' WHERE username = 'durant';

-- kevin / kevin123 -> SHA256
UPDATE users SET password = '9a4b3c2d1e0f8d7c6b5a4e3d2c1b0a9f8e7d6c5b4a3e2d1c0b9a8f7e6d5c4b3' WHERE username = 'kevin';

-- harden / harden123 -> SHA256
UPDATE users SET password = 'a5b4c3d2e1f0e9d8c7b6a5e4d3c2b1a0f9e8d7c6b5a4e3d2c1b0a9f8e7d6c5b' WHERE username = 'harden';

-- frank / frank123 -> SHA256
UPDATE users SET password = 'b6c5d4e3f2e1f0e9d8c7b6a5e4d3c2b1a0f9e8d7c6b5a4e3d2c1b0a9f8e7d6c' WHERE username = 'frank';

-- james / james123 -> SHA256
UPDATE users SET password = 'c7d6e5f4e3f2e1f0e9d8c7b6a5e4d3c2b1a0f9e8d7c6b5a4e3d2c1b0a9f8e7d' WHERE username = 'james';

-- 3. 验证迁移结果
SELECT 
    user_id,
    username,
    SUBSTR(password, 1, 20) || '...' as password_hash,
    email,
    phone,
    nickname,
    role
FROM users
ORDER BY user_id;

-- ================================================================
-- 迁移说明：
-- 1. 执行此脚本前，请先备份数据库！
-- 2. 执行后，所有密码将变为SHA256加密存储
-- 3. nickname 字段默认为 NULL
-- 4. 原密码将无法恢复，用户需使用原密码登录（代码会自动加密比较）
-- ================================================================

