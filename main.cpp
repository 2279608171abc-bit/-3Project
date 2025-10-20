#include "widget.h"
#include "loadqss.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // 加载并应用 QSS 样式
    LoadQSS::loadFile(":/QSS/style.qss", &a);
    
    Widget w;
    w.show();
    return a.exec();
}
