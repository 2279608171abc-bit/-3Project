#ifndef USERREGISTERMENU_H
#define USERREGISTERMENU_H

#include <QWidget>

namespace Ui {
class UserRegisterMenu;
}

class UserRegisterMenu : public QWidget
{
    Q_OBJECT

public:
    explicit UserRegisterMenu(QWidget *parent = nullptr);
    ~UserRegisterMenu();

private:
    Ui::UserRegisterMenu *ui;
};

#endif // USERREGISTERMENU_H
