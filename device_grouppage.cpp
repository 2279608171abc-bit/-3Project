#include "device_grouppage.h"
#include "ui_device_grouppage.h"
#include <QMessageBox>
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QHeaderView>

device_grouppage::device_grouppage(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::device_grouppage),
    sqlModel(nullptr),
    queryModel(nullptr)
{
    ui->setupUi(this);
    
    // 初始化数据访问对象
    deviceDao = new Admin_DeviceDao();
    
    // 设置窗口标题
    this->setWindowTitle("设备分组管理");
    
    // 初始化字段和分组
    initializeFields();
    initializeGroups();
    
    // 设置状态栏初始消息
    ui->statusbar->showMessage("请先打开数据库，然后选择分组方式");
}

device_grouppage::~device_grouppage()
{
    if(queryModel) delete queryModel;
    delete ui;
    delete deviceDao;
}

// 初始化所有可用字段
void device_grouppage::initializeFields()
{
    allFields["type"] = "类型";
    allFields["location"] = "位置";
    allFields["manufacturer"] = "制造商";
    allFields["model"] = "型号";
    allFields["installation_date"] = "安装日期";
}

// 初始化默认分组
void device_grouppage::initializeGroups()
{
    // 默认添加类型和位置分组
    currentGroups["type"] = "类型";
    currentGroups["location"] = "位置";
    
    // 更新菜单
    updateGroupMenu();
}

// 更新分组菜单
void device_grouppage::updateGroupMenu()
{
    // 查找分组菜单
    groupMenu = nullptr;
    foreach (QAction *action, ui->menuBar->actions()) {
        if (action->menu() && action->menu()->title() == "选择分组方式") {
            groupMenu = action->menu();
            break;
        }
    }
    
    if (!groupMenu) {
        return;  // 菜单在UI文件中已定义，不需要动态创建
    }
    
    // 更新UI中定义的默认分组菜单项的文本
    if (currentGroups.contains("type")) {
        ui->actiongroupbytype->setText("按" + currentGroups["type"] + "分组");
    }
    if (currentGroups.contains("location")) {
        ui->actiongroupbylocation->setText("按" + currentGroups["location"] + "分组");
    }
    
    // 清空动态添加的菜单项（保留UI中定义的默认分组）
    // 只清理 actionFieldMap 中的动态分组
    QMapIterator<QAction*, QString> iter(actionFieldMap);
    while (iter.hasNext()) {
        iter.next();
        groupMenu->removeAction(iter.key());
        delete iter.key();
    }
    actionFieldMap.clear();
    
    // 添加动态分组（除了type和location这两个默认的）
    QMapIterator<QString, QString> i(currentGroups);
    while (i.hasNext()) {
        i.next();
        // 跳过默认分组（它们已在UI中定义）
        if (i.key() != "type" && i.key() != "location") {
            addGroupToMenu(i.key(), i.value());
        }
    }
}

// 添加分组菜单项
void device_grouppage::addGroupToMenu(const QString &fieldName, const QString &displayName)
{
    QAction *action = groupMenu->addAction("按" + displayName + "分组");
    actionFieldMap[action] = fieldName;
    connect(action, &QAction::triggered, this, &device_grouppage::onDynamicGroupTriggered);
}

// 删除分组菜单项
void device_grouppage::removeGroupFromMenu(const QString &fieldName)
{
    // 通过 actionFieldMap 查找并删除对应的 Action
    QMapIterator<QAction*, QString> i(actionFieldMap);
    while (i.hasNext()) {
        i.next();
        if (i.value() == fieldName) {
            groupMenu->removeAction(i.key());
            actionFieldMap.remove(i.key());
            delete i.key();
            break;
        }
    }
}

// 设置表头中文显示
void device_grouppage::editHeaderData()
{
    if (!sqlModel) return;
    
    sqlModel->setHeaderData(0, Qt::Horizontal, "设备ID");
    sqlModel->setHeaderData(1, Qt::Horizontal, "设备名称");
    sqlModel->setHeaderData(2, Qt::Horizontal, "类型");
    sqlModel->setHeaderData(3, Qt::Horizontal, "位置");
    sqlModel->setHeaderData(4, Qt::Horizontal, "制造商");
    sqlModel->setHeaderData(5, Qt::Horizontal, "型号");
    sqlModel->setHeaderData(6, Qt::Horizontal, "安装日期");
    
    // 设置表格交替行变色
    ui->tableView->setAlternatingRowColors(true);
    
    // 设置表格列宽自适应
    ui->tableView->horizontalHeader()->setStretchLastSection(true);  // 最后一列自动拉伸
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);  // 允许手动调整
    
    // 设置各列的初始宽度
    ui->tableView->setColumnWidth(0, 80);   // 设备ID
    ui->tableView->setColumnWidth(1, 150);  // 设备名称
    ui->tableView->setColumnWidth(2, 120);  // 类型
    ui->tableView->setColumnWidth(3, 150);  // 位置
    ui->tableView->setColumnWidth(4, 120);  // 制造商
    ui->tableView->setColumnWidth(5, 120);  // 型号
    ui->tableView->setColumnWidth(6, 120);  // 安装日期
    
    // 设置行高
    ui->tableView->verticalHeader()->setDefaultSectionSize(35);  // 设置默认行高为35像素
    
    // 设置表格选择行为
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);  // 选择整行
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);  // 单行选择
}

//打开设备表
void device_grouppage::on_actionopendevicedb_triggered()
{
    // 使用 DAO 打开数据库并获取表模型
    sqlModel = deviceDao->openDeviceTable(this);
    
    if(!sqlModel){
        QMessageBox::critical(this, "错误", "打开数据库失败！");
        ui->statusbar->showMessage("数据库连接失败");
        return;
    }
    
    // 设置表格视图的模型
    ui->tableView->setModel(sqlModel);
    
    // 设置表头中文
    editHeaderData();
    
    // 显示成功消息
    ui->statusbar->showMessage(QString("查询成功：共 %1 条数据").arg(sqlModel->rowCount()));
    qDebug() << "数据库打开成功，共" << sqlModel->rowCount() << "条数据";
}

// 按字段分组的通用函数
void device_grouppage::groupByField(const QString &fieldName, const QString &fieldDisplayName)
{
    if(!sqlModel){
        QMessageBox::warning(this, "警告", "请先打开数据库！");
        return;
    }
    
    // 创建查询模型
    if(queryModel) delete queryModel;
    queryModel = new QSqlQueryModel(this);
    
    // 构建SQL查询语句，按指定字段分组并排序
    QString queryStr = QString(
        "SELECT device_id, name, type, location, manufacturer, model, installation_date "
        "FROM devices "
        "ORDER BY %1, name"
    ).arg(fieldName);
    
    queryModel->setQuery(queryStr, deviceDao->getDatabase());
    
    if(queryModel->lastError().isValid()){
        QMessageBox::critical(this, "错误", "查询失败：" + queryModel->lastError().text());
        qDebug() << "查询失败：" << queryModel->lastError().text();
        return;
    }
    
    // 设置表格视图的模型
    ui->tableView->setModel(queryModel);
    
    // 设置表头
    queryModel->setHeaderData(0, Qt::Horizontal, "设备ID");
    queryModel->setHeaderData(1, Qt::Horizontal, "设备名称");
    queryModel->setHeaderData(2, Qt::Horizontal, "类型");
    queryModel->setHeaderData(3, Qt::Horizontal, "位置");
    queryModel->setHeaderData(4, Qt::Horizontal, "制造商");
    queryModel->setHeaderData(5, Qt::Horizontal, "型号");
    queryModel->setHeaderData(6, Qt::Horizontal, "安装日期");
    
    // 设置表格交替行变色
    ui->tableView->setAlternatingRowColors(true);
    
    // 设置表格列宽自适应
    ui->tableView->horizontalHeader()->setStretchLastSection(true);  // 最后一列自动拉伸
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);  // 允许手动调整
    
    // 设置各列的初始宽度
    ui->tableView->setColumnWidth(0, 80);   // 设备ID
    ui->tableView->setColumnWidth(1, 150);  // 设备名称
    ui->tableView->setColumnWidth(2, 120);  // 类型
    ui->tableView->setColumnWidth(3, 150);  // 位置
    ui->tableView->setColumnWidth(4, 120);  // 制造商
    ui->tableView->setColumnWidth(5, 120);  // 型号
    ui->tableView->setColumnWidth(6, 120);  // 安装日期
    
    // 设置行高
    ui->tableView->verticalHeader()->setDefaultSectionSize(35);  // 设置默认行高为35像素
    
    // 设置表格选择行为
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);  // 选择整行
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);  // 单行选择
    
    // 显示成功消息
    ui->statusbar->showMessage(QString("按 %1 分组显示：共 %2 条数据").arg(fieldDisplayName).arg(queryModel->rowCount()));
    qDebug() << "按" << fieldDisplayName << "分组成功";
}

// 按类型分组
void device_grouppage::on_actiongroupbytype_triggered()
{
    groupByField("type", "类型");
}

// 按位置分组
void device_grouppage::on_actiongroupbylocation_triggered()
{
    groupByField("location", "位置");
}

// 动态分组槽函数
void device_grouppage::onDynamicGroupTriggered()
{
    QAction *action = qobject_cast<QAction*>(sender());
    if (!action) return;
    
    QString fieldName = actionFieldMap[action];
    QString displayName = currentGroups[fieldName];
    
    groupByField(fieldName, displayName);
}


//返回设备管理界面
void device_grouppage::on_actionbackspace_triggered()
{
    this->close();
}

// 工具栏-重命名分组
void device_grouppage::on_rename_triggered()
{
    if (currentGroups.isEmpty()) {
        QMessageBox::information(this, "提示", "当前没有分组可以重命名！");
        return;
    }
    
    // 创建并显示重命名分组页面（独立窗口）
    DeviceGroupRename *renamePage = new DeviceGroupRename();
    renamePage->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    renamePage->setWindowFlags(Qt::Window);  // 设置为独立窗口
    renamePage->setGroupList(currentGroups);
    
    // 连接信号
    connect(renamePage, &DeviceGroupRename::groupRenamed, this, &device_grouppage::onGroupRenamed);
    
    // 显示新窗口
    renamePage->show();
    renamePage->raise();  // 提升到最前
    renamePage->activateWindow();  // 激活窗口
}

// 工具栏-删除分组
void device_grouppage::on_delgroup_triggered()
{
    if (currentGroups.isEmpty()) {
        QMessageBox::information(this, "提示", "当前没有分组可以删除！");
        return;
    }
    
    // 创建并显示删除分组页面（独立窗口）
    delDevicegroup *delPage = new delDevicegroup();
    delPage->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    delPage->setWindowFlags(Qt::Window);  // 设置为独立窗口
    delPage->setGroupList(currentGroups);
    
    // 连接信号
    connect(delPage, &delDevicegroup::groupDeleted, this, &device_grouppage::onGroupDeleted);
    
    // 显示新窗口
    delPage->show();
    delPage->raise();  // 提升到最前
    delPage->activateWindow();  // 激活窗口
}

// 处理添加分组
void device_grouppage::onGroupAdded(const QString &fieldName, const QString &displayName)
{
    if (currentGroups.contains(fieldName)) {
        QMessageBox::warning(this, "警告", "该分组已存在！");
        return;
    }
    
    // 添加分组
    currentGroups[fieldName] = displayName;
    
    // 更新菜单
    updateGroupMenu();
    
    ui->statusbar->showMessage(QString("成功添加分组：%1").arg(displayName));
    qDebug() << "添加分组：" << fieldName << "->" << displayName;
    
    // 记录添加分组日志
    LogHelper::logOperation("管理员添加设备分组：" + displayName + " (" + fieldName + ")");
}

// 处理删除分组
void device_grouppage::onGroupDeleted(const QString &fieldName)
{
    if (!currentGroups.contains(fieldName)) {
        QMessageBox::warning(this, "警告", "该分组不存在！");
        return;
    }
    
    QString displayName = currentGroups[fieldName];
    
    // 删除分组
    currentGroups.remove(fieldName);
    
    // 更新菜单
    updateGroupMenu();
    
    ui->statusbar->showMessage(QString("成功删除分组：%1").arg(displayName));
    qDebug() << "删除分组：" << fieldName;
    
    // 记录删除分组日志
    LogHelper::logOperation("管理员删除设备分组：" + displayName + " (" + fieldName + ")");
}

// 处理重命名分组
void device_grouppage::onGroupRenamed(const QString &fieldName, const QString &newDisplayName)
{
    if (!currentGroups.contains(fieldName)) {
        QMessageBox::warning(this, "警告", "该分组不存在！");
        return;
    }
    
    QString oldDisplayName = currentGroups[fieldName];
    
    // 重命名分组
    currentGroups[fieldName] = newDisplayName;
    
    // 更新菜单
    updateGroupMenu();
    
    ui->statusbar->showMessage(QString("成功重命名分组：%1 -> %2").arg(oldDisplayName).arg(newDisplayName));
    qDebug() << "重命名分组：" << fieldName << oldDisplayName << "->" << newDisplayName;
    
    // 记录重命名分组日志
    LogHelper::logOperation("管理员重命名设备分组：" + oldDisplayName + " -> " + newDisplayName);
}

// 工具栏-添加新分组
void device_grouppage::on_addnewgroup_triggered()
{
    // 计算可用字段（排除已有分组）
    QMap<QString, QString> availableFields;
    QMapIterator<QString, QString> i(allFields);
    while (i.hasNext()) {
        i.next();
        if (!currentGroups.contains(i.key())) {
            availableFields[i.key()] = i.value();
        }
    }
    
    if (availableFields.isEmpty()) {
        QMessageBox::information(this, "提示", "所有字段都已添加为分组！");
        return;
    }
    
    // 创建并显示添加分组页面（独立窗口）
    device_addnewgroup *addPage = new device_addnewgroup();
    addPage->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    addPage->setWindowFlags(Qt::Window);  // 设置为独立窗口
    addPage->setAvailableFields(availableFields);
    
    // 连接信号
    connect(addPage, &device_addnewgroup::groupAdded, this, &device_grouppage::onGroupAdded);
    
    // 显示新窗口
    addPage->show();
    addPage->raise();  // 提升到最前
    addPage->activateWindow();  // 激活窗口
}
