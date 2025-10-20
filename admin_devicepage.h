#ifndef ADMIN_DEVICEPAGE_H
#define ADMIN_DEVICEPAGE_H

#include <QMainWindow>
#include <QSqlTableModel>
#include "admin_devicedao.h"

namespace Ui {
class admin_devicepage;
}

class admin_devicepage : public QMainWindow
{
    Q_OBJECT

public:
    explicit admin_devicepage(QWidget *parent = nullptr);
    ~admin_devicepage();

private slots:
    void on_actionopendevicedb_triggered();

    void on_Add_triggered();

    void on_delete_2_triggered();

    void on_save_triggered();

    void on_cancel_triggered();

    void on_exit_triggered();

    void on_device_group_triggered();

private:
    Ui::admin_devicepage *ui;
    Admin_DeviceDao *deviceDao;
    QSqlTableModel *sqlModel;
    
    // 辅助函数
    void editHeaderData();  // 设置表头中文显示
};

#endif // ADMIN_DEVICEPAGE_H
