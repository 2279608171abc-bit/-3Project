#include "admin_userpage.h"
#include "ui_admin_userpage.h"
#include <QMessageBox>
#include <QDebug>
#include <QSqlError>
#include <QHeaderView>
#include "loghelper.h"
#include "passwordhelper.h"

admin_userpage::admin_userpage(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::admin_userpage),
    sqlModel(nullptr)
{
    ui->setupUi(this);
    
    // 初始化数据访问对象
    userDao = new Admin_UserDao();
    
    // 设置窗口标题
    this->setWindowTitle("用户数据管理");
    
    // 设置状态栏初始消息
    ui->statusbar->showMessage("请先打开数据库");
}

admin_userpage::~admin_userpage()
{
    delete ui;
    delete userDao;
}

// 设置表头中文显示
void admin_userpage::editHeaderData()
{
    if (!sqlModel) return;
    
    sqlModel->setHeaderData(0, Qt::Horizontal, "用户ID");
    sqlModel->setHeaderData(1, Qt::Horizontal, "用户名");
    sqlModel->setHeaderData(2, Qt::Horizontal, "密码");
    sqlModel->setHeaderData(3, Qt::Horizontal, "邮箱");
    sqlModel->setHeaderData(4, Qt::Horizontal, "手机号");
    sqlModel->setHeaderData(5, Qt::Horizontal, "角色");
    
    // 设置表格交替行变色
    ui->tableView->setAlternatingRowColors(true);
    
    // 设置表格列宽自适应
    ui->tableView->horizontalHeader()->setStretchLastSection(true);  // 最后一列自动拉伸
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);  // 允许手动调整
    
    // 设置各列的初始宽度比例
    ui->tableView->setColumnWidth(0, 80);   // 用户ID
    ui->tableView->setColumnWidth(1, 120);  // 用户名
    ui->tableView->setColumnWidth(2, 180);  // 密码（哈希值较长）
    ui->tableView->setColumnWidth(3, 200);  // 邮箱
    ui->tableView->setColumnWidth(4, 120);  // 手机号
    ui->tableView->setColumnWidth(5, 100);  // 角色
    
    // 设置行高
    ui->tableView->verticalHeader()->setDefaultSectionSize(35);  // 设置默认行高为35像素
    
    // 设置表格选择行为
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);  // 选择整行
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);  // 单行选择
}

//管理员打开User表
void admin_userpage::on_OpenDataBase_triggered()
{
    // 使用 DAO 打开数据库并获取表模型
    sqlModel = userDao->openUserTable(this);
    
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

//管理员添加User信息
void admin_userpage::on_add_triggered()
{
    if(!sqlModel){
        QMessageBox::warning(this, "警告", "请先打开数据库！");
        return;
    }
    
    // 在表格末尾插入新行
    int rowCount = sqlModel->rowCount();
    sqlModel->insertRow(rowCount);
    
    ui->statusbar->showMessage("已添加新行，请输入数据后点击保存");
}

//管理员删除User信息
void admin_userpage::on_Delete_triggered()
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
    
    // 删除前确认
    int state = QMessageBox::question(this, "确认删除", 
                                     "您确定要删除选中的用户吗？\n此操作不可撤销！", 
                                     QMessageBox::Yes | QMessageBox::No);
    
    if(state == QMessageBox::Yes){
        // 获取要删除的用户信息
        QString username = sqlModel->data(sqlModel->index(index.row(), 1)).toString();
        int userId = sqlModel->data(sqlModel->index(index.row(), 0)).toInt();
        
        // 删除选中的行
        if(sqlModel->removeRow(index.row())){
            // 立即提交删除操作
            if(sqlModel->submitAll()){
                ui->statusbar->showMessage("删除成功");
                qDebug() << "删除成功";
                
                // 记录删除日志
                LogHelper::logOperation("管理员删除用户：" + username, 0, userId);
            } else {
                QMessageBox::critical(this, "错误", "删除失败：" + sqlModel->lastError().text());
                sqlModel->revertAll();  // 回滚操作
                LogHelper::logException("删除用户失败：" + sqlModel->lastError().text());
            }
        }
    }
}

//管理员保存User信息
void admin_userpage::on_save_triggered()
{
    if(!sqlModel){
        QMessageBox::warning(this, "警告", "请先打开数据库！");
        return;
    }
    
    // 在提交前，对所有修改的密码进行加密处理
    for(int row = 0; row < sqlModel->rowCount(); row++){
        QModelIndex passwordIndex = sqlModel->index(row, 2);  // 密码列是第2列
        QString password = sqlModel->data(passwordIndex).toString().trimmed();
        
        // 检查是否为明文密码（哈希值是64位十六进制字符串）
        // 如果密码不是64位长度，或者包含非十六进制字符，说明是明文密码
        bool isPlainText = false;
        if(password.length() != 64){
            isPlainText = true;
        } else {
            // 检查是否全是十六进制字符
            for(int i = 0; i < password.length(); i++){
                QChar c = password[i];
                if(!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))){
                    isPlainText = true;
                    break;
                }
            }
        }
        
        // 如果是明文密码，进行加密
        if(isPlainText && !password.isEmpty()){
            QString hashedPassword = PasswordHelper::hashPassword(password);
            sqlModel->setData(passwordIndex, hashedPassword);
            qDebug() << "密码已加密，行：" << row;
        }
    }
    
    // 提交所有更改
    if(sqlModel->submitAll()){
        ui->statusbar->showMessage("保存成功");
        QMessageBox::information(this, "成功", "数据保存成功！");
        qDebug() << "保存成功";
        
        // 记录保存日志（添加或修改用户）
        LogHelper::logOperation("管理员保存用户数据（添加/修改用户）");
    } else {
        ui->statusbar->showMessage("保存失败");
        QMessageBox::critical(this, "错误", "保存失败：" + sqlModel->lastError().text());
        qDebug() << "保存失败：" << sqlModel->lastError().text();
        LogHelper::logException("保存用户数据失败：" + sqlModel->lastError().text());
    }
}

//管理员撤回上一个操作
void admin_userpage::on_cancel_triggered()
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
void admin_userpage::on_exit_triggered()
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

//查询某一位user的信息
void admin_userpage::on_pushButton_select_clicked()
{
    if(!sqlModel){
        QMessageBox::warning(this, "警告", "请先打开数据库！");
        return;
    }
    
    // 获取输入的用户名
    QString username = ui->lineEdit_search->text().trimmed();
    
    if(username.isEmpty()){
        // 如果搜索框为空，显示所有数据
        sqlModel->setFilter("");
        ui->statusbar->showMessage(QString("显示所有数据：共 %1 条").arg(sqlModel->rowCount()));
    } else {
        // 根据用户名过滤
        QString filter = QString("username = '%1'").arg(username);
        sqlModel->setFilter(filter);
        ui->statusbar->showMessage(QString("查询结果：共 %1 条数据").arg(sqlModel->rowCount()));
    }
}
