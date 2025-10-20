#ifndef ADMIN_USERPAGE_H
#define ADMIN_USERPAGE_H

#include <QMainWindow>
#include <QSqlTableModel>
#include "admin_userdao.h"

namespace Ui {
class admin_userpage;
}

class admin_userpage : public QMainWindow
{
    Q_OBJECT

public:
    explicit admin_userpage(QWidget *parent = nullptr);
    ~admin_userpage();

private slots:
    void on_OpenDataBase_triggered();

    void on_add_triggered();

    void on_Delete_triggered();

    void on_save_triggered();

    void on_cancel_triggered();

    void on_exit_triggered();

    void on_pushButton_select_clicked();

private:
    Ui::admin_userpage *ui;
    Admin_UserDao *userDao;
    QSqlTableModel *sqlModel;
    
    // 辅助函数
    void editHeaderData();  // 设置表头中文显示
};

#endif // ADMIN_USERPAGE_H
