#include "device_addnewgroup.h"
#include "ui_device_addnewgroup.h"
#include <QMessageBox>

device_addnewgroup::device_addnewgroup(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::device_addnewgroup)
{
    ui->setupUi(this);
    this->setWindowTitle("添加新的分组");
    
    // 设置固定窗口大小
    this->setFixedSize(666, 501);
    
    // 初始化默认可用字段
    availableFields["manufacturer"] = "制造商";
    availableFields["model"] = "型号";
    availableFields["installation_date"] = "安装日期";
    
    // 填充ComboBox
    ui->comboBox->clear();
    QMapIterator<QString, QString> i(availableFields);
    while (i.hasNext()) {
        i.next();
        ui->comboBox->addItem(i.value(), i.key());
    }
}

device_addnewgroup::~device_addnewgroup()
{
    delete ui;
}

// 设置可用的字段列表
void device_addnewgroup::setAvailableFields(const QMap<QString, QString> &fields)
{
    availableFields = fields;
    
    // 重新填充ComboBox
    ui->comboBox->clear();
    QMapIterator<QString, QString> i(fields);
    while (i.hasNext()) {
        i.next();
        ui->comboBox->addItem(i.value(), i.key());
    }
}

// 确定分组
void device_addnewgroup::on_pushButton_confirmgroup_clicked()
{
    if (ui->comboBox->currentIndex() < 0) {
        QMessageBox::warning(this, "警告", "请选择要添加的分组字段！");
        return;
    }
    
    QString fieldName = ui->comboBox->currentData().toString();
    QString displayName = ui->comboBox->currentText();
    
    // 确认添加
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认",
        QString("确定要添加 \"%1\" 分组吗？").arg(displayName),
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        emit groupAdded(fieldName, displayName);
        QMessageBox::information(this, "成功", "分组添加成功！");
        this->close();
    }
}

// 取消分组
void device_addnewgroup::on_pushButton_cancelgroup_clicked()
{
    this->close();
}
