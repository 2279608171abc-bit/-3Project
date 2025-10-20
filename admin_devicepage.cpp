#include "admin_devicepage.h"
#include "ui_admin_devicepage.h"
#include "device_grouppage.h"
#include <QMessageBox>
#include <QDebug>
#include <QSqlError>
#include <QHeaderView>
#include "loghelper.h"

admin_devicepage::admin_devicepage(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::admin_devicepage),
    sqlModel(nullptr)
{
    ui->setupUi(this);
    
    // 初始化数据访问对象
    deviceDao = new Admin_DeviceDao();
    
    // 设置窗口标题
    this->setWindowTitle("设备数据管理");
    
    // 设置状态栏初始消息
    ui->statusbar->showMessage("请先打开数据库");
}

admin_devicepage::~admin_devicepage()
{
    delete ui;
    delete deviceDao;
}

// 设置表头中文显示
void admin_devicepage::editHeaderData()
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

//管理员打开Device表
void admin_devicepage::on_actionopendevicedb_triggered()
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

//管理员添加设备信息
void admin_devicepage::on_Add_triggered()
{
    if(!sqlModel){
        QMessageBox::warning(this, "警告", "请先打开数据库！");
        return;
    }
    
    // 在表格末尾插入新行
    int rowCount = sqlModel->rowCount();
    sqlModel->insertRow(rowCount);
    
    ui->statusbar->showMessage("已添加新行，请输入设备数据后点击保存");
}

//管理员删除设备信息
void admin_devicepage::on_delete_2_triggered()
{
    if(!sqlModel){
        QMessageBox::warning(this, "警告", "请先打开数据库！");
        return;
    }
    
    // 获取当前选中的行
    QModelIndex index = ui->tableView->currentIndex();
    
    if(!index.isValid()){
        QMessageBox::warning(this, "警告", "请先选择要删除的行！");
        return;
    }
    
    // 获取设备名称用于确认提示
    QString deviceName = sqlModel->data(sqlModel->index(index.row(), 1)).toString();
    
    // 删除前确认
    int state = QMessageBox::question(this, "确认删除", 
                                     QString("您确定要删除设备 \"%1\" 吗？\n此操作不可撤销！").arg(deviceName), 
                                     QMessageBox::Yes | QMessageBox::No);
    
    if(state == QMessageBox::Yes){
        // 获取要删除的设备信息
        int deviceId = sqlModel->data(sqlModel->index(index.row(), 0)).toInt();
        
        // 删除选中的行
        if(sqlModel->removeRow(index.row())){
            // 立即提交删除操作
            if(sqlModel->submitAll()){
                ui->statusbar->showMessage("删除成功");
                qDebug() << "删除成功";
                
                // 记录删除日志
                LogHelper::logOperation("管理员删除设备：" + deviceName, 0, deviceId);
            } else {
                QMessageBox::critical(this, "错误", "删除失败：" + sqlModel->lastError().text());
                sqlModel->revertAll();  // 回滚操作
                LogHelper::logException("删除设备失败：" + sqlModel->lastError().text());
            }
        }
    }
}

//管理员保存设备信息
void admin_devicepage::on_save_triggered()
{
    if(!sqlModel){
        QMessageBox::warning(this, "警告", "请先打开数据库！");
        return;
    }
    
    // 数据验证
    bool hasEmptyField = false;
    QString errorMsg;
    
    for(int row = 0; row < sqlModel->rowCount(); row++){
        // 检查必填字段（除了device_id可能是自动生成的）
        for(int col = 1; col < 7; col++){  // 从名称到安装日期
            QModelIndex index = sqlModel->index(row, col);
            QString value = sqlModel->data(index).toString().trimmed();
            
            if(value.isEmpty()){
                hasEmptyField = true;
                errorMsg = QString("第 %1 行的 %2 不能为空！")
                    .arg(row + 1)
                    .arg(sqlModel->headerData(col, Qt::Horizontal).toString());
                break;
            }
        }
        if(hasEmptyField) break;
    }
    
    if(hasEmptyField){
        QMessageBox::warning(this, "数据验证失败", errorMsg);
        return;
    }
    
    // 提交所有更改
    if(sqlModel->submitAll()){
        ui->statusbar->showMessage("保存成功");
        QMessageBox::information(this, "成功", "设备数据保存成功！");
        qDebug() << "保存成功";
        
        // 记录保存日志
        LogHelper::logOperation("管理员保存设备数据（添加/修改设备）");
    } else {
        ui->statusbar->showMessage("保存失败");
        QMessageBox::critical(this, "错误", "保存失败：" + sqlModel->lastError().text());
        qDebug() << "保存失败：" << sqlModel->lastError().text();
        LogHelper::logException("保存设备数据失败：" + sqlModel->lastError().text());
    }
}

//管理员撤回上一个操作
void admin_devicepage::on_cancel_triggered()
{
    if(!sqlModel){
        QMessageBox::warning(this, "警告", "请先打开数据库！");
        return;
    }
    
    // 回滚所有未提交的更改
    sqlModel->revertAll();
    ui->statusbar->showMessage("已撤销所有未保存的更改");
    QMessageBox::information(this, "提示", "已撤销所有未保存的更改！");
}

//返回管理员端界面
void admin_devicepage::on_exit_triggered()
{
    // 检查是否有未保存的更改
    if(sqlModel && sqlModel->isDirty()){
        int state = QMessageBox::question(this, "确认退出", 
                                         "您有未保存的更改，确定要退出吗？", 
                                         QMessageBox::Yes | QMessageBox::No);
        if(state == QMessageBox::No){
            return;
        }
    }
    
    // 关闭窗口
    this->close();
}

//进入设备分组界面
void admin_devicepage::on_device_group_triggered()
{
    if(!sqlModel){
        QMessageBox::warning(this, "警告", "请先打开数据库！");
        return;
    }
    
    // 创建并显示设备分组界面
    device_grouppage *groupPage = new device_grouppage();
    groupPage->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    groupPage->show();
}
