#ifndef ADMINOPERATIONINTERFACE_H
#define ADMINOPERATIONINTERFACE_H

#include <QWidget>
#include "datamonitorpage.h"
#include "alertmanager.h"
#include "logmanager.h"

namespace Ui {
class AdminOperationInterface;
}

class AdminOperationInterface : public QWidget
{
    Q_OBJECT

public:
    explicit AdminOperationInterface(QWidget *parent = nullptr);
    ~AdminOperationInterface();

    // 设置管理员信息
    void setAdminInfo(const QString &username);

private slots:
    void on_pushButton_user_clicked();
    void on_pushButton_user_2_clicked();
    void on_pushButton_dataMonitor_clicked();
    void on_pushButton_alert_clicked();
    void on_pushButton_log_clicked();

private:
    Ui::AdminOperationInterface *ui;
    QString currentUsername;
};

#endif // ADMINOPERATIONINTERFACE_H
