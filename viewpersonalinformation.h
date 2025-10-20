#ifndef VIEWPERSONALINFORMATION_H
#define VIEWPERSONALINFORMATION_H

#include <QWidget>
#include "userdao.h"

namespace Ui {
class ViewPersonalInformation;
}

class ViewPersonalInformation : public QWidget
{
    Q_OBJECT

public:
    explicit ViewPersonalInformation(QWidget *parent = nullptr);
    ~ViewPersonalInformation();
    
    // 设置用户名并加载用户信息
    void setUsername(const QString &username);

private slots:
    void on_pushButton_confirm_clicked();

private:
    Ui::ViewPersonalInformation *ui;
    UserDao *userDao;
    QString currentUsername;
    
    // 加载用户信息
    void loadUserInfo();
};

#endif // VIEWPERSONALINFORMATION_H
