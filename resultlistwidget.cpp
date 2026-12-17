#include "resultlistwidget.h"
#include "ui_resultlistwidget.h"
#include "resultitem.h"

ResultListWidget::ResultListWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ResultListWidget)
{
    ui->setupUi(this);
}

ResultListWidget::~ResultListWidget()
{
    delete ui;
}

void ResultListWidget::addResultItem(QString time, QString deviceID, bool result)
{
    // ----- Result Count ---------
    ui->count_value->setNum(ui->count_value->text().toInt()+1);

    if (result)
        ui->pass_value->setNum(ui->pass_value->text().toInt()+1);
    else
        ui->ng_value->setNum(ui->ng_value->text().toInt()+1);
    // ----------------------------

    ResultItem *pItem =  new ResultItem(this);
    pItem->setResultItem(time, deviceID, result);

    QListWidgetItem *item = new QListWidgetItem;
    item->setSizeHint(pItem->size());

    ui->listWidget->insertItem(0, item);  // on the top
    //ui->listWidget->addItem(item);      // on the bottom
    ui->listWidget->setItemWidget(item, pItem);
}