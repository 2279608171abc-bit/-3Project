#include "serialsimulatordata.h"
#include "ui_serialsimulatordata.h"

serialSimulatorData::serialSimulatorData(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::serialSimulatorData),
    currentDataId(1)  // 从data_id=1开始
{
    ui->setupUi(this);
    this->setWindowTitle("串口数据模拟器");
    
    // 初始化数据访问对象
    dataDao = new DataDao(this);
    dataDao->openDatabase();
    
    // 初始化告警检测引擎
    alarmEngine = new AlarmEngine(this);
    
    // 获取可用串口列表
    QList<QSerialPortInfo> list = QSerialPortInfo::availablePorts();
    foreach(const QSerialPortInfo &serialportinfo, list) {
        ui->comboBox_Port->addItem(serialportinfo.portName());
    }

    //比特率
    QComboBox *baudComBox = ui->comboBox_Baud;
    baudComBox->addItem("9600",QSerialPort::Baud9600);
    baudComBox->addItem("19200",QSerialPort::Baud19200);
    baudComBox->addItem("115200",QSerialPort::Baud115200);

    //数据位
    QComboBox *DataBit = ui->comboBox_Data;
    DataBit->addItem("5",QSerialPort::Data5);
    DataBit->addItem("6",QSerialPort::Data6);
    DataBit->addItem("7",QSerialPort::Data7);
    DataBit->addItem("8",QSerialPort::Data8);
    DataBit->setCurrentIndex(3);  // 默认选择8

    //校验位
    QComboBox *Parity = ui->comboBox_Parity;
    Parity->addItem("NONE",QSerialPort::NoParity);
    Parity->addItem("EVEN",QSerialPort::EvenParity);
    Parity->addItem("ODD",QSerialPort::OddParity);

    //停止位
    QComboBox *StopBit = ui->comboBox_Stop;
    StopBit->addItem("1",QSerialPort::OneStop);
    StopBit->addItem("2",QSerialPort::TwoStop);

    //初始化串口对象
    serialport = new QSerialPort;
    
    // 显示使用说明
    ui->plainTextEdit->appendPlainText("=== 串口数据模拟器 ===");
    ui->plainTextEdit->appendPlainText("支持两种数据格式：");
    ui->plainTextEdit->appendPlainText("1. CSV格式: 温度,湿度,光照");
    ui->plainTextEdit->appendPlainText("   例如: 25.5,60.2,500.0");
    ui->plainTextEdit->appendPlainText("2. JSON格式: {\"temperature\":25.5,\"humid\":60.2,\"light\":500.0}");
    ui->plainTextEdit->appendPlainText("   例如: {\"temperature\":36.5,\"humid\":60.0,\"light\":600.0}");
    ui->plainTextEdit->appendPlainText("数据将依次写入data_id为1,2,3,4,5,6,7,8的记录");
    ui->plainTextEdit->appendPlainText("========================================\n");
}

serialSimulatorData::~serialSimulatorData()
{
    if(serialport->isOpen()){
        serialport->close();
    }
    delete ui;
}

// 打开串口按钮
void serialSimulatorData::on_pushButton_opendata_clicked()
{
    if(ui->pushButton_opendata->text() == "打开串口"){
        //获取用户选择的下拉框数据
        QString PortName = ui->comboBox_Port->currentText();
        if(PortName.isEmpty()){
            QMessageBox::warning(this, "警告", "请选择串口！");
            return;
        }
        
        serialport->setPortName(PortName);
        serialport->setBaudRate(ui->comboBox_Baud->currentData().toInt());

        QSerialPort::DataBits SelectdataBit =
                static_cast<QSerialPort::DataBits>(ui->comboBox_Data->currentData().toInt());
        serialport->setDataBits(SelectdataBit);

        QSerialPort::Parity SelectParity =
                static_cast<QSerialPort::Parity>(ui->comboBox_Parity->currentData().toInt());
        serialport->setParity(SelectParity);

        QSerialPort::StopBits SelectStopBits =
                static_cast<QSerialPort::StopBits>(ui->comboBox_Stop->currentData().toInt());
        serialport->setStopBits(SelectStopBits);

        //打开串口
        if(serialport->open(QIODevice::ReadWrite)){
            qDebug() << "串口打开成功:" << PortName;
            ui->pushButton_opendata->setText("关闭串口");
            ui->plainTextEdit->appendPlainText(">>> 串口已打开，等待数据...\n");
            
            //连接数据接收信号
            connect(serialport, &QSerialPort::readyRead, this, &serialSimulatorData::onSerialDataReceived);
            
            // 记录打开串口日志
            LogHelper::logOperation("管理员打开串口：" + PortName);
        }
        else {
            qDebug() << "串口打开失败";
            QMessageBox::critical(this, "错误", "串口打开失败！\n请检查串口是否被占用。");
        }
    }
    else{
        if(serialport->isOpen())
        {
            QString portName = serialport->portName();
            disconnect(serialport, &QSerialPort::readyRead, this, &serialSimulatorData::onSerialDataReceived);
            serialport->close();
            ui->pushButton_opendata->setText("打开串口");
            ui->plainTextEdit->appendPlainText("\n>>> 串口已关闭\n");
            qDebug() << "串口已关闭";
            
            // 记录关闭串口日志
            LogHelper::logOperation("管理员关闭串口：" + portName);
        }
    }
}

// 发送数据按钮
void serialSimulatorData::on_pushButton_senddata_clicked()
{
    if(!serialport->isOpen()){
        QMessageBox::warning(this, "警告", "请先打开串口！");
        return;
    }
    
    QString sendData = ui->plainTextEdit_2->toPlainText();
    if(sendData.isEmpty()){
        QMessageBox::warning(this, "警告", "发送数据不能为空！");
        return;
    }
    
    serialport->write(sendData.toUtf8());
    qDebug() << "发送数据：" << sendData;
}

// 串口数据接收槽函数
void serialSimulatorData::onSerialDataReceived()
{
    // 读取接收到的数据
    QString receivedData = QString::fromUtf8(serialport->readAll());
    
    if(receivedData.isEmpty()){
        return;
    }
    
    // 按行分割数据（支持 \n 或 \r\n 换行符）
    QStringList lines = receivedData.split(QRegExp("[\r\n]+"), QString::SkipEmptyParts);
    
    // 逐行处理数据
    for(const QString &line : lines){
        QString trimmedLine = line.trimmed();
        
        if(trimmedLine.isEmpty()){
            continue;  // 跳过空行
        }
        
        // 显示接收到的数据
        ui->plainTextEdit->appendPlainText("接收: " + trimmedLine);
        
        // 解析并保存数据到数据库
        parseAndSaveData(trimmedLine);
    }
}

// 解析接收到的数据并保存到数据库
void serialSimulatorData::parseAndSaveData(const QString &data)
{
    double temperature = 0.0;
    double humid = 0.0;
    double light = 0.0;
    bool parseSuccess = false;
    
    // 尝试解析JSON格式
    if(data.trimmed().startsWith("{") && data.trimmed().endsWith("}")){
        QJsonParseError jsonError;
        QJsonDocument jsonDoc = QJsonDocument::fromJson(data.toUtf8(), &jsonError);
        
        if(jsonError.error == QJsonParseError::NoError && jsonDoc.isObject()){
            QJsonObject jsonObj = jsonDoc.object();
            
            if(jsonObj.contains("temperature") && jsonObj.contains("humid") && jsonObj.contains("light")){
                temperature = jsonObj["temperature"].toDouble();
                humid = jsonObj["humid"].toDouble();
                light = jsonObj["light"].toDouble();
                parseSuccess = true;
                ui->plainTextEdit->appendPlainText("✓ JSON格式解析成功");
            } else {
                ui->plainTextEdit->appendPlainText("❌ JSON格式错误！缺少必要字段 (temperature, humid, light)");
                return;
            }
        } else {
            ui->plainTextEdit->appendPlainText("❌ JSON解析失败：" + jsonError.errorString());
            return;
        }
    }
    // 尝试解析CSV格式（逗号分隔）
    else if(data.contains(",")){
        QStringList values = data.split(',');
        
        if(values.size() != 3){
            ui->plainTextEdit->appendPlainText("❌ CSV格式错误！应为: 温度,湿度,光照");
            return;
        }
        
        bool ok1, ok2, ok3;
        temperature = values[0].trimmed().toDouble(&ok1);
        humid = values[1].trimmed().toDouble(&ok2);
        light = values[2].trimmed().toDouble(&ok3);
        
        if(!ok1 || !ok2 || !ok3){
            ui->plainTextEdit->appendPlainText("❌ CSV数据转换失败！请检查数据格式");
            return;
        }
        parseSuccess = true;
        ui->plainTextEdit->appendPlainText("✓ CSV格式解析成功");
    }
    else{
        ui->plainTextEdit->appendPlainText("❌ 不支持的数据格式！请使用JSON或CSV格式");
        return;
    }
    
    if(!parseSuccess){
        return;
    }
    
    // 写入数据库（data_id从1到4循环）
    bool success = dataDao->updateSensorData(currentDataId, temperature, humid, light);
    
    if(success){
        ui->plainTextEdit->appendPlainText(QString("✓ 数据已保存到data_id=%1: T=%2, H=%3, L=%4")
                                          .arg(currentDataId)
                                          .arg(temperature, 0, 'f', 1)
                                          .arg(humid, 0, 'f', 1)
                                          .arg(light, 0, 'f', 1));
        
        // 记录接收数据日志
        LogHelper::logOperation(QString("接收串口数据并写入设备%1: T=%2,H=%3,L=%4")
                               .arg(currentDataId)
                               .arg(temperature, 0, 'f', 1)
                               .arg(humid, 0, 'f', 1)
                               .arg(light, 0, 'f', 1), 
                               0, currentDataId);
        
        // 🔔 自动检测告警（数据写入成功后）
        int alarmCount = alarmEngine->checkAlarms(currentDataId, temperature, humid, light);
        if(alarmCount > 0){
            ui->plainTextEdit->appendPlainText(QString("🔔 触发了 %1 个告警！").arg(alarmCount));
        }
        
        // 循环更新data_id (1->2->3->4->5->6->7->8->1...)
        currentDataId++;
        if(currentDataId > 8){
            currentDataId = 1;
            ui->plainTextEdit->appendPlainText("--- 循环回到data_id=1 ---");
        }
    }
    else{
        ui->plainTextEdit->appendPlainText("❌ 数据库写入失败！");
        LogHelper::logException("串口数据写入数据库失败");
    }
}
