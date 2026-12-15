#include "testitem02form.h"
#include "ui_testitem02form.h"

TestItem02Form::TestItem02Form(QWidget *parent)
    : TestForm(parent)
    , ui(new Ui::TestItem02Form)
{
    ui->setupUi(this);
    connect(&reSendTimer, SIGNAL(timeout()), this, SLOT(reSendCmd()));
}

TestItem02Form::~TestItem02Form()
{
    delete ui;
}

void TestItem02Form::startTest()
{
    count = 0;
    reSendTimer.start(1000);
}

void TestItem02Form::prepareClose()
{
    if (reSendTimer.isActive()) {
        reSendTimer.stop();
    }
    QTimer::singleShot(100, this, [=]() {
        emit readyToBeDeleted();
    });
}

void TestItem02Form::reSendCmd(void)
{
    qDebug() << "TestItem02Form::reSendCmd";
    static int toggle = 0;

    if(toggle != 0) {
        toggle = 0;
        ui->label->setText("TestItem2");
    } else {
        toggle = 1;
        ui->label->setText("TestItem02");
    }

    count++;
    if(count >=3) {
        qDebug() << "testResult(true)";
        count = 0;
        emit setResult(E_PASS);
    }
}
