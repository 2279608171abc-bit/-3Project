#include "userregistermenu.h"
#include "ui_userregistermenu.h"

UserRegisterMenu::UserRegisterMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UserRegisterMenu)
{
    ui->setupUi(this);
}

UserRegisterMenu::~UserRegisterMenu()
{
    delete ui;
}
