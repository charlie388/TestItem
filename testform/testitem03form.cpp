#include "testitem03form.h"
#include "ui_testitem03form.h"

TestItem03Form::TestItem03Form(QWidget *parent)
    : TestForm(parent)
    , ui(new Ui::TestItem03Form)
{
    ui->setupUi(this);
    connect(&reSendTimer, SIGNAL(timeout()), this, SLOT(reSendCmd()));
}

TestItem03Form::~TestItem03Form()
{
    delete ui;
}

void TestItem03Form::startTest()
{
    reSendTimer.start(1000);
}

void TestItem03Form::prepareClose()
{
    if (reSendTimer.isActive()) {
        reSendTimer.stop();
    }
    QTimer::singleShot(100, this, [=]() {
        emit readyToBeDeleted();
    });
}

void TestItem03Form::reSendCmd(void)
{
    qDebug() << "TestItem03Form::reSendCmd";
    static int toggle = 0;
    if(toggle != 0) {
        toggle = 0;
        ui->label->setText("TestItem3");
    } else {
        toggle = 1;
        ui->label->setText("TestItem03");
    }
}
