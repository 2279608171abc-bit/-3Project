#ifndef DEVICE_GROUPPAGE_H
#define DEVICE_GROUPPAGE_H

#include <QMainWindow>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QMap>
#include <QMenu>
#include "admin_devicedao.h"
#include "device_addnewgroup.h"
#include "deldevicegroup.h"
#include "devicegrouprename.h"
#include "loghelper.h"

namespace Ui {
class device_grouppage;
}

class device_grouppage : public QMainWindow
{
    Q_OBJECT

public:
    explicit device_grouppage(QWidget *parent = nullptr);
    ~device_grouppage();

private slots:
    void on_actionopendevicedb_triggered();
    void on_actionbackspace_triggered();
    
    // 工具栏按钮槽函数
    void on_rename_triggered();
    void on_delgroup_triggered();
    
    // 菜单栏分组槽函数
    void on_actiongroupbytype_triggered();
    void on_actiongroupbylocation_triggered();
    
    // 动态分组菜单槽
    void onDynamicGroupTriggered();
    
    // 信号处理槽
    void onGroupAdded(const QString &fieldName, const QString &displayName);
    void onGroupDeleted(const QString &fieldName);
    void onGroupRenamed(const QString &fieldName, const QString &newDisplayName);

    void on_addnewgroup_triggered();

private:
    Ui::device_grouppage *ui;
    Admin_DeviceDao *deviceDao;
    QSqlTableModel *sqlModel;
    QSqlQueryModel *queryModel;
    
    // 分组管理
    QMap<QString, QString> currentGroups;  // 字段名 -> 显示名
    QMap<QString, QString> allFields;      // 所有可用字段
    QMap<QAction*, QString> actionFieldMap; // Action -> 字段名映射
    QMenu *groupMenu;  // 分组菜单
    
    // 辅助函数
    void editHeaderData();  // 设置表头中文显示
    void groupByField(const QString &fieldName, const QString &fieldDisplayName);  // 按字段分组
    void initializeFields();  // 初始化字段列表
    void initializeGroups();  // 初始化默认分组
    void updateGroupMenu();   // 更新分组菜单
    void addGroupToMenu(const QString &fieldName, const QString &displayName);  // 添加分组菜单项
    void removeGroupFromMenu(const QString &fieldName);  // 删除分组菜单项
};

#endif // DEVICE_GROUPPAGE_H
