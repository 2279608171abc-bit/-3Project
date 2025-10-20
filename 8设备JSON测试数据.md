# 📋 8设备JSON格式测试数据

## ✨ 功能更新

### 1. **设备数量扩充**
- 从4个设备扩充到8个设备
- data_id: 1 → 2 → 3 → 4 → 5 → 6 → 7 → 8 → 1（循环）

### 2. **支持JSON数据格式**
- 新增JSON格式解析支持
- 保留原CSV格式兼容性
- 自动识别数据格式

---

## 📊 数据格式说明

### JSON格式（推荐）
```json
{"temperature":25.5,"humid":60.2,"light":500.0}
```

### CSV格式（兼容）
```
25.5,60.2,500.0
```

---

## 🧪 测试数据

### 测试组1：正常数据（JSON格式 - 8个设备）

按顺序发送以下8条数据：

```json
{"temperature":25.0,"humid":60.0,"light":500.0}
{"temperature":28.0,"humid":55.0,"light":520.0}
{"temperature":30.0,"humid":60.0,"light":450.0}
{"temperature":35.0,"humid":58.0,"light":480.0}
{"temperature":26.0,"humid":62.0,"light":510.0}
{"temperature":27.0,"humid":59.0,"light":490.0}
{"temperature":29.0,"humid":61.0,"light":505.0}
{"temperature":31.0,"humid":57.0,"light":495.0}
```

**预期结果：** 
- 依次写入设备1-8
- 所有数据正常，不触发告警 ✅

---

### 测试组2：触发告警（设备1, 3, 4）

```json
{"temperature":40.0,"humid":60.0,"light":600.0}
{"temperature":28.0,"humid":55.0,"light":520.0}
{"temperature":260.0,"humid":55.0,"light":450.0}
{"temperature":65.0,"humid":58.0,"light":480.0}
{"temperature":26.0,"humid":62.0,"light":510.0}
{"temperature":27.0,"humid":59.0,"light":490.0}
{"temperature":29.0,"humid":61.0,"light":505.0}
{"temperature":31.0,"humid":57.0,"light":495.0}
```

**预期结果：**
- 设备1: 🔔 temperature=40.0 > 35，触发高温告警
- 设备3: 🔔 temperature=260.0 > 250，触发烤箱过热
- 设备4: 🔔 temperature=65.0 > 60，触发屏幕过热

---

### 测试组3：自动恢复（恢复正常数据）

```json
{"temperature":25.0,"humid":60.0,"light":500.0}
{"temperature":28.0,"humid":55.0,"light":520.0}
{"temperature":30.0,"humid":60.0,"light":450.0}
{"temperature":35.0,"humid":58.0,"light":480.0}
{"temperature":26.0,"humid":62.0,"light":510.0}
{"temperature":27.0,"humid":59.0,"light":490.0}
{"temperature":29.0,"humid":61.0,"light":505.0}
{"temperature":31.0,"humid":57.0,"light":495.0}
```

**预期结果：**
- 设备1: ✅ 自动处理告警（温度恢复到25.0）
- 设备3: ✅ 自动处理告警（温度恢复到30.0）
- 设备4: ✅ 自动处理告警（温度恢复到35.0）

---

## 🎯 混合格式测试

可以同时使用CSV和JSON格式：

```
25.0,60.0,500.0
{"temperature":28.0,"humid":55.0,"light":520.0}
30.0,60.0,450.0
{"temperature":35.0,"humid":58.0,"light":480.0}
```

系统会自动识别并正确解析！

---

## 📊 告警规则配置建议（8个设备）

在告警管理中为新设备添加规则：

| 设备ID | 描述 | 条件 | 动作 |
|--------|------|------|------|
| 1 | 高温告警 | temperature > 35 | Notify user |
| 2 | 低湿度告警 | humid < 30 | Send email |
| 3 | 烤箱过热 | temperature > 250 | Shut down device |
| 4 | 屏幕过热 | temperature > 60 | Send SMS |
| 5 | 高湿度告警 | humid > 80 | Notify user |
| 6 | 低温告警 | temperature < 5 | Send email |
| 7 | 强光告警 | light > 1000 | Notify user |
| 8 | 弱光告警 | light < 100 | Notify user |

---

## 🔍 JSON格式说明

### 必须的字段：
- `temperature` - 温度值（浮点数）
- `humid` - 湿度值（浮点数）
- `light` - 光照值（浮点数）

### 格式要求：
- ✅ 必须是有效的JSON格式
- ✅ 所有字段都必须存在
- ✅ 字段名必须严格匹配（区分大小写）
- ✅ 值必须是数字类型

### 正确示例：
```json
{"temperature":25.5,"humid":60.2,"light":500.0}
```

### 错误示例：
```json
{"temp":25.5,"humid":60.2,"light":500.0}        ❌ 字段名错误
{"temperature":"25.5","humid":60.2,"light":500} ❌ 不应该用引号包数字
{"temperature":25.5,"humid":60.2}               ❌ 缺少light字段
```

---

## 🧪 完整测试流程

### 步骤1：打开串口模拟器
管理员界面 → 数据监控 → 模拟串口输入

### 步骤2：发送JSON测试数据

一次性复制以下数据到发送框：

```json
{"temperature":40.0,"humid":60.0,"light":600.0}
{"temperature":28.0,"humid":55.0,"light":520.0}
{"temperature":260.0,"humid":55.0,"light":450.0}
{"temperature":65.0,"humid":58.0,"light":480.0}
{"temperature":26.0,"humid":62.0,"light":510.0}
{"temperature":27.0,"humid":59.0,"light":490.0}
{"temperature":29.0,"humid":61.0,"light":505.0}
{"temperature":31.0,"humid":57.0,"light":495.0}
```

### 步骤3：发送恢复数据

```json
{"temperature":25.0,"humid":60.0,"light":500.0}
{"temperature":28.0,"humid":55.0,"light":520.0}
{"temperature":30.0,"humid":60.0,"light":450.0}
{"temperature":35.0,"humid":58.0,"light":480.0}
{"temperature":26.0,"humid":62.0,"light":510.0}
{"temperature":27.0,"humid":59.0,"light":490.0}
{"temperature":29.0,"humid":61.0,"light":505.0}
{"temperature":31.0,"humid":57.0,"light":495.0}
```

### 步骤4：查看结果

1. **实时监控**：选择设备1-8，查看各设备数据
2. **告警记录**：查看触发的告警和自动处理情况
3. **告警统计**：查看8个设备的告警统计

---

## 📝 串口接收窗口显示

```
接收: {"temperature":40.0,"humid":60.0,"light":600.0}
✓ JSON格式解析成功
✓ 数据已保存到data_id=1: T=40.0, H=60.0, L=600.0
🔔 触发了 1 个告警！

接收: {"temperature":28.0,"humid":55.0,"light":520.0}
✓ JSON格式解析成功
✓ 数据已保存到data_id=2: T=28.0, H=55.0, L=520.0

...

接收: {"temperature":25.0,"humid":60.0,"light":500.0}
✓ JSON格式解析成功
✓ 数据已保存到data_id=1: T=25.0, H=60.0, L=500.0
  自动处理了 1 条未处理告警，处理时间: 2025-10-20 xx:xx:xx
--- 循环回到data_id=1 ---
```

---

## 🎉 功能优势

### JSON格式优势：
- ✅ 更规范的数据结构
- ✅ 易于扩展（可添加更多字段）
- ✅ 便于调试和阅读
- ✅ 行业标准格式

### 8设备支持：
- ✅ 覆盖数据库中所有设备
- ✅ 更真实的物联网场景
- ✅ 可同时监控更多设备

祝测试顺利！🚀

