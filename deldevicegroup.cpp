#include "deldevicegroup.h"
#include "ui_deldevicegroup.h"
#include <QMessageBox>

delDevicegroup::delDevicegroup(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::delDevicegroup)
{
    ui->setupUi(this);
    this->setWindowTitle("删除分组");
    
    // 设置固定窗口大小
    this->setFixedSize(841, 577);
}

delDevicegroup::~delDevicegroup()
{
    delete ui;
}

// 设置当前分组列表
void delDevicegroup::setGroupList(const QMap<QString, QString> &groups)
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
}

// 确定删除
void delDevicegroup::on_pushButton_confirmDel_clicked()
{
    if (ui->comboBox->currentIndex() < 0) {
        QMessageBox::warning(this, "警告", "请选择要删除的分组！");
        return;
    }
    
    QString fieldName = ui->comboBox->currentData().toString();
    QString displayName = currentGroups[fieldName];
    
    // 确认删除
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认",
        QString("确定要删除 \"%1\" 分组吗？\n删除后该分组将从菜单中移除。").arg(displayName),
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        emit groupDeleted(fieldName);
        QMessageBox::information(this, "成功", "分组删除成功！");
        this->close();
    }
}

// 取消删除
void delDevicegroup::on_pushButton_cancelDel_clicked()
{
    this->close();
}
