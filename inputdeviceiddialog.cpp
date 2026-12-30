#include "inputdeviceiddialog.h"
#include "ui_inputdeviceiddialog.h"
#include <QMessageBox>

InputDeviceIDDialog::InputDeviceIDDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::InputDeviceIDDialog)
{
    ui->setupUi(this);
    connect(ui->deviceid_lineEdit, &QLineEdit::textEdited, this, &InputDeviceIDDialog::onDeviceid_lineEditTextEdited);
    connect(ui->enter_pushButton, &QPushButton::clicked, this, &InputDeviceIDDialog::onEnter_pushButtonClicked);
}

InputDeviceIDDialog::~InputDeviceIDDialog()
{
    delete ui;
}

QString InputDeviceIDDialog::deviceID()
{
    return ui->deviceid_lineEdit->text().toUpper();
}

void InputDeviceIDDialog::onEnter_pushButtonClicked()
{
    QString deviceId = ui->deviceid_lineEdit->text();
    if(deviceId.length() == 13 &&
        (deviceId.at(0) == QChar('A') || deviceId.at(0) == QChar('C') || deviceId.at(0) == QChar('P')) ) {
        accept();
    } else {
        QMessageBox msgBox;
        msgBox.setWindowTitle("格式錯誤");
        msgBox.setText(tr("首字元須為'A'或'C'或'P'，\r\n長度須為13個字元。"));
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
    }
}


void InputDeviceIDDialog::onDeviceid_lineEditTextEdited(const QString &arg1)
{
    ui->deviceid_lineEdit->setText(arg1.toUpper());
}

