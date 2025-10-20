#ifndef REGISTRATIONINTERFACE_H
#define REGISTRATIONINTERFACE_H

#include <QWidget>
#include "userdatamenu.h"

namespace Ui {
class RegistrationInterface;
}

class RegistrationInterface : public QWidget
{
    Q_OBJECT

public:
    explicit RegistrationInterface(QWidget *parent = nullptr);
    ~RegistrationInterface();

private slots:
    void on_pushButton_clicked();

private:
    Ui::RegistrationInterface *ui;
    UserDataMenu *userdatamenu;
    
    // 辅助函数
    bool validateInput();  // 验证输入是否为空
    bool checkUniqueness(const QString &username, const QString &password, const QString &email);  // 检查唯一性
    bool insertUser(const QString &username, const QString &password, const QString &email, const QString &phone, const QString &role);  // 插入用户
};

#endif // REGISTRATIONINTERFACE_H
