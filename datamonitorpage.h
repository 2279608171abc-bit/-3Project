#ifndef DATAMONITORPAGE_H
#define DATAMONITORPAGE_H

#include <QMainWindow>
#include "realtimemonitorpage.h"
#include "serialsimulatordata.h"
#include "historydatapage.h"

namespace Ui {
class DataMonitorPage;
}

class DataMonitorPage : public QMainWindow
{
    Q_OBJECT

public:
    explicit DataMonitorPage(QWidget *parent = nullptr);
    ~DataMonitorPage();

private slots:
    void on_pushButton_Realtime_clicked();
    void on_pushButton_Serial_clicked();
    void on_pushButton_History_clicked();

private:
    Ui::DataMonitorPage *ui;
};

#endif // DATAMONITORPAGE_H
