#include "config.h"
#include <QSettings>
#include <QApplication>
#include <QFile>
#include <QSerialPort>
#include <qregularexpression.h>

Config::Config()
{
    filePath = QApplication::applicationDirPath();
    filePath += CFG_FILE;

    if (!QFile::exists(filePath))
        creatDefaultCfg();
    
    // Ensure new keys exist even if file exists
    // (Checked SpeedTest group initialization)

    if (getCfgValue("SpeedTest", "Speed").isEmpty())
        setCfgValue("SpeedTest", "Speed", "45");

    if (getCfgValue("SpeedTest", "Rpm").isEmpty())
        setCfgValue("SpeedTest", "Rpm", "3000");

    if (getCfgValue("SpeedTest", "Hz").isEmpty())
    {
        setCfgValue("SpeedTest", "Hz", "0");
        setCfgValue("SpeedTest", "P", "8");
    }
}

QString Config::getCfgValue(QString group, QString key)
{
    QString value;

    QSettings settings(filePath, QSettings::IniFormat);
    // settings.setIniCodec("UTF-8");

    settings.beginGroup(group);
    if (!settings.contains(key))
        settings.setValue(key, "");
    value = settings.value(key).toString();
    settings.endGroup();

    return value;
}

void Config::setCfgValue(QString group, QString key, QString value)
{
    QSettings settings(filePath,QSettings::IniFormat);
    // settings.setIniCodec("UTF-8");

    settings.beginGroup(group);

    if (value.compare(settings.value(key).toString()))
        settings.setValue(key, value);

    settings.endGroup();
}

void Config::creatDefaultCfg()
{
    QSettings settings(filePath,QSettings::IniFormat);
    // settings.setIniCodec("UTF-8");

    settings.beginGroup("user");
    settings.setValue("station", "1");
    settings.setValue("mode", "");
    settings.setValue("id", "");
    settings.setValue("fw_info", "");
    settings.setValue("part_number", "");
    settings.endGroup();

    settings.beginGroup("SerialPort");
    settings.setValue("com", "");
    settings.setValue("baudrate",    QSerialPort::Baud9600);
    settings.setValue("dataBits",    QSerialPort::Data8);
    settings.setValue("stopBits",    QSerialPort::OneStop);
    settings.setValue("parity",      QSerialPort::NoParity);
    settings.setValue("flowControl", QSerialPort::NoFlowControl);
    settings.endGroup();

    settings.beginGroup("SerialPortCUR");
    settings.setValue("com", "");
    settings.setValue("baudrate",    QSerialPort::Baud9600);
    settings.setValue("cur-min", "500");
    settings.setValue("cur-max", "1000");

    settings.setValue("volt-min", "8000");
    settings.setValue("volt-max", "40000");
    settings.setValue("volt-deviation", "500");
    settings.endGroup();

    settings.beginGroup("4G");
    settings.setValue("csq", "10");
    settings.endGroup();

    settings.beginGroup("SpeedTest");
    settings.setValue("Hz", "0");
    settings.setValue("P", "8"); // Default to 8
    settings.endGroup();

    settings.beginGroup("id");
    settings.setValue("code", "");
    settings.endGroup();

    settings.beginGroup("G-SENSOR");
    settings.setValue("overX", "0.02");
    settings.setValue("overY", "0.02");
    settings.setValue("overZ", "0.02");
    settings.endGroup();

    settings.beginGroup("UTC-TIME");
    settings.setValue("vibrateInSec", "2");
    settings.endGroup();
}
