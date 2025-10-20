#ifndef DEVICEGROUPRENAME_H
#define DEVICEGROUPRENAME_H

#include <QWidget>
#include <QMap>

namespace Ui {
class DeviceGroupRename;
}

class DeviceGroupRename : public QWidget
{
    Q_OBJECT

public:
    explicit DeviceGroupRename(QWidget *parent = nullptr);
    ~DeviceGroupRename();
    
    // 设置当前分组列表
    void setGroupList(const QMap<QString, QString> &groups);

signals:
    // 重命名完成信号
    void groupRenamed(const QString &oldFieldName, const QString &newDisplayName);

private slots:
    void on_pushButton_confirmRename_clicked();
    void on_pushButton_cancelRename_clicked();
    void on_comboBox_currentIndexChanged(int index);

private:
    Ui::DeviceGroupRename *ui;
    QMap<QString, QString> currentGroups;  // 字段名 -> 显示名
};

#endif // DEVICEGROUPRENAME_H
