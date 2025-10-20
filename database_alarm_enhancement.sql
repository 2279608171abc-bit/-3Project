-- ================================================================
-- 蜗牛物联网监控平台 - 告警记录增强脚本
-- 版本: v1.6.1
-- 日期: 2025-10-20
-- 功能: 添加告警处理时间和处理人字段
-- ================================================================

-- 1. 为 alarm_records 表添加新字段
ALTER TABLE alarm_records ADD COLUMN handled_time TEXT;     -- 处理时间

-- 2. 为已有的已处理记录设置默认值
UPDATE alarm_records 
SET handled_time = timestamp
WHERE status = 1 AND handled_time IS NULL;

-- 3. 验证修改结果
SELECT 
    alarm_id,
    device_id,
    timestamp as 告警时间,
    status as 状态,
    handled_time as 处理时间,
    SUBSTR(content, 1, 30) || '...' as 告警内容
FROM alarm_records
ORDER BY alarm_id DESC
LIMIT 10;

-- ================================================================
-- 使用说明：
-- 1. 在 Navicat 或其他数据库工具中执行此脚本
-- 2. handled_time: 记录告警被处理的时间
-- 3. 未处理的告警该字段为 NULL
-- ================================================================

