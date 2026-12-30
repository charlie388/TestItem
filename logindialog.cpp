#include "logindialog.h"
#include "ui_logindialog.h"
#include <QSettings>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QFileDialog>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
    connect(ui->fw_info_sel_pushButton, &QPushButton::clicked, this, &LoginDialog::onFw_info_sel_pushButtonClicked);
    connect(ui->enter_pushButton, &QPushButton::clicked, this, &LoginDialog::onEnter_pushButtonClicked);
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::setMode(QString str)
{
    ui->model_comboBox->setCurrentText(str);
}

void LoginDialog::setUserID(QString str)
{
    if (str.length())
        ui->user_lineEdit->setText(str);
}

void LoginDialog::setComport(QString str)
{
    if (str.length())
        ui->port_comboBox->setCurrentText(str);
}

void LoginDialog::setFwInfo(QString str)
{
    if (str.length())
        ui->fw_info_lineEdit->setText(str);
}

void LoginDialog::setPartNumber(QString str)
{
    partNumber = str;
}

QString LoginDialog::getMode()
{
    return ui->model_comboBox->currentText();
}

QString LoginDialog::getUserID()
{
    return ui->user_lineEdit->text();
}

QString LoginDialog::getComport()
{
    return ui->port_comboBox->currentText();
}

QString LoginDialog::getFwInfo()
{
    return ui->fw_info_lineEdit->text();
}

QString LoginDialog::getPartNumber()
{
    return ui->part_number_comboBox->currentText();
}

void LoginDialog::showEvent(QShowEvent *event) {
    QDialog::showEvent(event);

    // comport
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts())
        ui->port_comboBox->addItem(info.portName());

    QString filePath = QApplication::applicationDirPath();
    filePath += "/cfg/part_number.ini";
    QSettings settings(filePath, QSettings::IniFormat);
    settings.sync();
    QStringList groupNames = settings.childGroups();
    // Iterate over the list and print each group name
    int i = 0;
    foreach (const QString &name, groupNames) {
        ui->part_number_comboBox->addItem(name);
        if(partNumber == name) {
            ui->part_number_comboBox->setCurrentIndex(i);
        }
        i++;
    }
}

void LoginDialog::onEnter_pushButtonClicked()
{
    if (ui->user_lineEdit->text().length())
        accept();
}

void LoginDialog::onFw_info_sel_pushButtonClicked()
{
    QString dirpath = QFileDialog::getExistingDirectory(this, "目錄選擇", "./", QFileDialog::ShowDirsOnly);
    if(dirpath.length()) {
        ui->fw_info_lineEdit->setText(dirpath);
    }
}

