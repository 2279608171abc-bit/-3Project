#include "devicegrouprename.h"
#include "ui_devicegrouprename.h"
#include <QMessageBox>

DeviceGroupRename::DeviceGroupRename(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DeviceGroupRename)
{
    ui->setupUi(this);
    this->setWindowTitle("重命名分组");
    
    // 设置固定窗口大小
    this->setFixedSize(700, 400);
}

DeviceGroupRename::~DeviceGroupRename()
{
    delete ui;
}

// 设置当前分组列表
void DeviceGroupRename::setGroupList(const QMap<QString, QString> &groups)
{
    currentGroups = groups;
    
    // 清空并重新填充ComboBox
    ui->comboBox->clear();
    
    QMapIterator<QString, QString> i(groups);
    while (i.hasNext()) {
        i.next();
        // 显示格式：显示名 (字段名)
        ui->comboBox->addItem(i.value() + " (" + i.key() + ")", i.key());
    }
    
    // 如果有分组，显示第一个的当前名称
    if (ui->comboBox->count() > 0) {
        QString fieldName = ui->comboBox->currentData().toString();
        ui->lineEdit_newName->setText(currentGroups[fieldName]);
    }
}

// 下拉框选择改变时更新当前名称
void DeviceGroupRename::on_comboBox_currentIndexChanged(int index)
{
    if (index >= 0) {
        QString fieldName = ui->comboBox->currentData().toString();
        ui->lineEdit_newName->setText(currentGroups[fieldName]);
    }
}

// 确认重命名
void DeviceGroupRename::on_pushButton_confirmRename_clicked()
{
    if (ui->comboBox->currentIndex() < 0) {
        QMessageBox::warning(this, "警告", "请选择要重命名的分组！");
        return;
    }
    
    QString newName = ui->lineEdit_newName->text().trimmed();
    if (newName.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入新的分组名称！");
        return;
    }
    
    QString fieldName = ui->comboBox->currentData().toString();
    QString oldName = currentGroups[fieldName];
    
    if (newName == oldName) {
        QMessageBox::information(this, "提示", "名称未改变！");
        return;
    }
    
    // 确认重命名
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认",
        QString("确定要将 \"%1\" 重命名为 \"%2\" 吗？").arg(oldName).arg(newName),
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        emit groupRenamed(fieldName, newName);
        QMessageBox::information(this, "成功", "分组重命名成功！");
        this->close();
    }
}

// 取消重命名
void DeviceGroupRename::on_pushButton_cancelRename_clicked()
{
    this->close();
}
