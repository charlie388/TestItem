#include "serialportdialog.h"
#include "ui_serialportdialog.h"

SerialPortDialog::SerialPortDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SerialPortDialog)
{
    ui->setupUi(this);

    // comport
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts())
    {
        ui->port_comboBox->addItem(info.portName());
    }

    // baud rate
    QMetaEnum  baudEnum = QMetaEnum::fromType<QSerialPort::BaudRate>();
    for (int i=0; i<baudEnum.keyCount(); i++)
    {
        if (-1 != baudEnum.value(i))
            ui->baudrate_comboBox->addItem(QString::number(baudEnum.value(i)));
    }
    ui->baudrate_comboBox->setCurrentText(QString::number(baudEnum.keyToValue("Baud9600")));

    // data bits
    QMetaEnum  databitsEnum = QMetaEnum::fromType<QSerialPort::DataBits>();
    for (int i=0; i<databitsEnum.keyCount(); i++)
    {
        if (-1 != databitsEnum.value(i))
            ui->databits_comboBox->addItem(QString::number(databitsEnum.value(i)));
    }
    ui->databits_comboBox->setCurrentText(QString::number(databitsEnum.keyToValue("Data8")));

    // stop bits
    QMetaEnum  stopbitsEnum = QMetaEnum::fromType<QSerialPort::StopBits>();
    for (int i=0; i<stopbitsEnum.keyCount(); i++)
    {
        if (-1 != stopbitsEnum.value(i))
            ui->stopbits_comboBox->addItem(QString::number(stopbitsEnum.value(i)));
    }
    ui->stopbits_comboBox->setCurrentText(QString::number(stopbitsEnum.keyToValue("OneStop")));

    // parity
    QMetaEnum  parityEnum = QMetaEnum::fromType<QSerialPort::Parity>();
    for (int i=0; i<parityEnum.keyCount(); i++)
    {
        if (-1 != parityEnum.value(i))
            ui->parity_comboBox->addItem(QString(parityEnum.key(i)));
    }
    ui->parity_comboBox->setCurrentText(QString::number(parityEnum.keyToValue("NoParity")));

    // flow control
    QMetaEnum  flowControlEnum = QMetaEnum::fromType<QSerialPort::FlowControl>();
    for (int i=0; i<flowControlEnum.keyCount(); i++)
    {
        if (-1 != flowControlEnum.value(i))
            ui->flowcontrol_comboBox->addItem(QString(flowControlEnum.key(i)));
    }
    ui->flowcontrol_comboBox->setCurrentText(QString::number(flowControlEnum.keyToValue("NoFlowControl")));
}

SerialPortDialog::~SerialPortDialog()
{
    delete ui;
}

bool SerialPortDialog::openSerialPort(QSerialPort &serialPort)
{
    serialPort.setPortName(ui->port_comboBox->currentText());

    // baud rate
    QMetaEnum  baudEnum = QMetaEnum::fromType<QSerialPort::BaudRate>();
    serialPort.setBaudRate(baudEnum.value(ui->baudrate_comboBox->currentIndex()));

    // data bits
    QMetaEnum  databitsEnum = QMetaEnum::fromType<QSerialPort::DataBits>();
    serialPort.setDataBits(QSerialPort::DataBits(databitsEnum.value(ui->databits_comboBox->currentIndex())));

    // stop bits
    QMetaEnum  stopbitsEnum = QMetaEnum::fromType<QSerialPort::StopBits>();
    serialPort.setStopBits(QSerialPort::StopBits(stopbitsEnum.value(ui->stopbits_comboBox->currentIndex())));

    // parity
    QMetaEnum  parityEnum = QMetaEnum::fromType<QSerialPort::Parity>();
    serialPort.setParity(QSerialPort::Parity(parityEnum.value(ui->parity_comboBox->currentIndex())));

    // flow control
    QMetaEnum  flowControlEnum = QMetaEnum::fromType<QSerialPort::FlowControl>();
    serialPort.setFlowControl(QSerialPort::FlowControl(flowControlEnum.value(ui->flowcontrol_comboBox->currentIndex())));

    qDebug() << "portName:" << serialPort.portName();
    qDebug() << "baudRate:" <<  serialPort.baudRate();
    qDebug() << "dataBits:" <<  serialPort.dataBits();
    qDebug() << "stopBits:" <<  serialPort.stopBits();
    qDebug() << "parity:" <<  serialPort.parity();
    qDebug() << "flowControl:" <<  serialPort.flowControl();

    return serialPort.open(QIODevice::ReadWrite);
}
