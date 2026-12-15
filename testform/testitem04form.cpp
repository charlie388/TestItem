#include "testitem04form.h"
#include "object/ui_testitem04form.h"
#include "ui_testitem04form.h"

TestItem04Form::TestItem04Form(QWidget *parent)
    : TestForm(parent)
    , ui(new Ui::TestItem04Form)
{
    ui->setupUi(this);
    connect(&reSendTimer, SIGNAL(timeout()), this, SLOT(reSendCmd()));
}

TestItem04Form::~TestItem04Form()
{
    delete ui;
}

void TestItem04Form::startTest()
{
    count = 0;
    reSendTimer.start(1000);
}

void TestItem04Form::prepareClose()
{
    if (reSendTimer.isActive()) {
        reSendTimer.stop();
    }
    QTimer::singleShot(100, this, [=]() {
        emit readyToBeDeleted();
    });
}

void TestItem04Form::reSendCmd(void)
{
    qDebug() << "TestItem02Form::reSendCmd";
    static int toggle = 0;

    if(toggle != 0) {
        toggle = 0;
        ui->label->setText("TestItem4");
    } else {
        toggle = 1;
        ui->label->setText("TestItem04");
    }

    count++;
    if(count >=3) {
        qDebug() << "testResult(true)";
        count = 0;
        emit setResult(E_PASS);
    }
}
