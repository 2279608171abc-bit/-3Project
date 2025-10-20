#ifndef DELDEVICEGROUP_H
#define DELDEVICEGROUP_H

#include <QWidget>
#include <QMap>

namespace Ui {
class delDevicegroup;
}

class delDevicegroup : public QWidget
{
    Q_OBJECT

public:
    explicit delDevicegroup(QWidget *parent = nullptr);
    ~delDevicegroup();
    
    // 设置当前分组列表
    void setGroupList(const QMap<QString, QString> &groups);

signals:
    // 删除分组信号
    void groupDeleted(const QString &fieldName);

private slots:
    void on_pushButton_confirmDel_clicked();
    void on_pushButton_cancelDel_clicked();

private:
    Ui::delDevicegroup *ui;
    QMap<QString, QString> currentGroups;  // 字段名 -> 显示名
};

#endif // DELDEVICEGROUP_H
