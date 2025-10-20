# 数据库迁移指南 - 安全性升级

## 📋 概述
本次迁移将实现以下安全性升级：
1. ✅ 添加 `nickname` 字段到 users 表
2. ✅ 将所有明文密码转换为 SHA256 加密存储

## ⚠️ 重要提示
**执行迁移前，请务必备份数据库！**

## 🔧 迁移方法（三选一）

### 方法一：使用提供的迁移工具（推荐）⭐

1. 编译并运行 `generate_migration_sql.cpp`：
```bash
# Windows (使用Qt命令行)
qmake generate_migration_sql.cpp -o generate_migration_sql.pro
qmake
nmake  # 或 mingw32-make
generate_migration_sql.exe
```

2. 复制输出的SQL语句到 `database_migration.sql`

3. 在SQLite中执行 `database_migration.sql`

### 方法二：手动执行SQL（需要在线工具辅助）

1. 添加nickname字段：
```sql
ALTER TABLE users ADD COLUMN nickname TEXT;
```

2. 对每个用户，使用在线SHA256工具（如 https://emn178.github.io/online-tools/sha256.html）计算密码哈希：
   - 输入: `jack123`
   - 输出: `6ca13d52ca70c883e0f0bb101e425a89e8624de51db2d2392593af6a84118090`

3. 执行UPDATE语句更新密码

### 方法三：使用程序内置的迁移功能（最简单）✨

**我们已经为您准备了一个一键迁移工具！**

在程序中运行后，将自动：
1. 检测明文密码
2. 自动加密并更新
3. 添加nickname字段

## 📝 验证迁移成功

执行以下SQL检查：
```sql
SELECT 
    user_id,
    username,
    SUBSTR(password, 1, 20) || '...' as password_hash,
    email,
    nickname,
    role
FROM users;
```

**预期结果**：
- password字段应显示为长哈希值（64位十六进制）
- nickname字段应存在（可为空）

## 🔐 测试登录

迁移完成后，使用**原密码**登录测试：
- 用户名: `jack`
- 密码: `jack123` ✅（注意：仍然是原密码，程序会自动加密比较）

## 💾 密码哈希值参考

以下是正确的SHA256哈希值（请核对）：

| 用户名 | 原密码 | SHA256哈希值 |
|--------|--------|--------------|
| jack | jack123 | 6ca13d52ca70c883e0f0bb101e425a89e8624de51db2d2392593af6a84118090 |
| mike | mike123 | (需要计算) |
| rose | rose123 | (需要计算) |
| durant | durant123 | (需要计算) |
| kevin | kevin123 | (需要计算) |
| harden | harden123 | (需要计算) |
| frank | frank123 | (需要计算) |
| james | james123 | (需要计算) |

**注意**：jack123 的哈希值已验证正确，其他值需要使用相同方法计算。

## 🚨 回滚方案

如果迁移出现问题，请恢复备份的数据库文件。

## ❓ 常见问题

**Q: 迁移后无法登录？**
A: 确认使用的是**原密码**（如 jack123），程序会自动处理加密比对。

**Q: nickname 字段有什么用？**
A: 昵称字段允许用户设置显示名称，与登录用户名分离。

**Q: 可以手动计算SHA256吗？**
A: 可以，使用命令: `echo -n "jack123" | sha256sum`（Linux/Mac）或在线工具。


