#ifndef USEROPERATIONINTERFACE_H
#define USEROPERATIONINTERFACE_H

#include <QWidget>

namespace Ui {
class UserOperationInterface;
}

class UserOperationInterface : public QWidget
{
    Q_OBJECT

public:
    explicit UserOperationInterface(QWidget *parent = nullptr);
    ~UserOperationInterface();

    // 设置用户信息
    void setUserInfo(const QString &username);

private slots:
    void on_pushButton_viewinfo_clicked();

    void on_pushButton_reviseinfo_clicked();

    void on_pushButton_revisepwd_clicked();

private:
    Ui::UserOperationInterface *ui;
    QString currentUsername;
};

#endif // USEROPERATIONINTERFACE_H
