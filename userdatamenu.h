#ifndef USERDATAMENU_H
#define USERDATAMENU_H

#include <QObject>
#include <QWidget>
#include <QSqlDatabase>
class UserDataMenu
{

public:
    UserDataMenu();
     QSqlDatabase  openDataBase();
};

#endif // USERDATAMENU_H
