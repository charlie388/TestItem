#include "resultitem.h"
#include "ui_resultitem.h"

ResultItem::ResultItem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ResultItem)
{
    ui->setupUi(this);
}

ResultItem::~ResultItem()
{
    delete ui;
}

void ResultItem::setResultItem(QString time, QString deviceID, bool result)
{
    ui->time->setText(time);
    ui->deviceid->setText(deviceID);
    if (result)
    {
        ui->result->setText("PASS");
        ui->result->setStyleSheet("QLabel { background: LightGray; color:green; border-width: 1px; border-style: solid; border-color:Gray;}");
    }
    else
    {
        ui->result->setText("NG");
        ui->result->setStyleSheet("QLabel { background: LightGray; color:red; border-width: 1px; border-style: solid; border-color:Gray;}");
    }
}
