#include "testitem01form.h"
#include "ui_testitem01form.h"

TestItem01Form::TestItem01Form(QWidget *parent)
    : TestForm(parent)
    , ui(new Ui::TestItem01Form)
{
    ui->setupUi(this);
    connect(&reSendTimer, SIGNAL(timeout()), this, SLOT(reSendCmd()));
}

TestItem01Form::~TestItem01Form()
{
    delete ui;
}

void TestItem01Form::startTest()
{
    reSendTimer.start(1000);
}

void TestItem01Form::prepareClose()
{
    if (reSendTimer.isActive()) {
        reSendTimer.stop();
    }
    QTimer::singleShot(100, this, [=]() {
        emit readyToBeDeleted();
    });
}

void TestItem01Form::reSendCmd(void)
{
    qDebug() << "TestItem01Form::reSendCmd";
    static int toggle = 0;
    if(toggle != 0) {
        toggle = 0;
        ui->label->setText("TestItem1");
    } else {
        toggle = 1;
        ui->label->setText("TestItem01");
    }
}
