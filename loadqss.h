#ifndef LOADQSS_H
#define LOADQSS_H
#include <QFile>
#include <QByteArray>

class LoadQSS
{
public:
    LoadQSS();
public:
    void loadFile(){



    }
public:
    template<class T> static void loadFile(QString filename,T *t){
    QFile file(filename);
    if(file.open(QIODevice::ReadOnly)){
        QByteArray arr = file.readAll();
        t->setStyleSheet(arr);


    }

    }
};

#endif // LOADQSS_H
