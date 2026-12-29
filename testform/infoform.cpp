#include "infoform.h"
#include "ui_infoform.h"

InfoForm::InfoForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::InfoForm)
{
    ui->setupUi(this);
    // ui->notice->setText("Hello");
}

InfoForm::~InfoForm()
{
    delete ui;
}

void InfoForm::setNotice(const QString text)
{
    ui->notice->setText(text);
}