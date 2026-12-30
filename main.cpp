#include "mainwindow.h"
#include "logindialog.h"
#include "config.h"

#include <QFile>
#include <QSettings>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //This part of code should be ahead of declaraction of "LoginDialog dialog;"
    QString filePath = QApplication::applicationDirPath();
    filePath += "/cfg/part_number.ini";
    if (!QFile::exists(filePath)) {
        QSettings settings(filePath,QSettings::IniFormat);
        settings.beginGroup("default");
        settings.setValue("sysVideoMode", "0"); // NTSC
        settings.setValue("language", "1"); // 繁體中文
        settings.setValue("timeZone", "68"); // UTC+08:00 Taipei
        settings.endGroup();
        settings.sync();
    }

    Config cfg;
    LoginDialog dialog;

    dialog.setMode(cfg.getCfgValue("user", "mode"));
    dialog.setUserID(cfg.getCfgValue("user", "id"));
    dialog.setComport(cfg.getCfgValue("SerialPort", "com"));
    dialog.setFwInfo(cfg.getCfgValue("user", "fw_info"));
    dialog.setPartNumber(cfg.getCfgValue("user", "part_number"));

    if (QDialog::Accepted == dialog.exec())
    {
        cfg.setCfgValue("user", "mode",     dialog.getMode());
        cfg.setCfgValue("user", "fw_info",     dialog.getFwInfo());
        cfg.setCfgValue("user", "part_number",  dialog.getPartNumber());

        MainWindow w;

        w.setOperator(dialog.getUserID());
        w.setSerialPort(dialog.getComport());

        w.show();
        return QCoreApplication::exec();
    }

    return false;
}
