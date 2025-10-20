#ifndef DEVICE_ADDNEWGROUP_H
#define DEVICE_ADDNEWGROUP_H

#include <QWidget>
#include <QMap>

namespace Ui {
class device_addnewgroup;
}

class device_addnewgroup : public QWidget
{
    Q_OBJECT

public:
    explicit device_addnewgroup(QWidget *parent = nullptr);
    ~device_addnewgroup();
    
    // 设置可用的字段列表（排除已有分组）
    void setAvailableFields(const QMap<QString, QString> &fields);

signals:
    // 添加新分组信号
    void groupAdded(const QString &fieldName, const QString &displayName);

private slots:
    void on_pushButton_confirmgroup_clicked();
    void on_pushButton_cancelgroup_clicked();

private:
    Ui::device_addnewgroup *ui;
    QMap<QString, QString> availableFields;  // 字段名 -> 显示名
};

#endif // DEVICE_ADDNEWGROUP_H
