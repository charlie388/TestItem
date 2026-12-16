#include "testform02.h"
#include "ui_testform02.h"

TestForm02::TestForm02(QWidget *parent)
    : TestForm(parent)
    , ui(new Ui::TestForm02)
{
    ui->setupUi(this);
    connect(&reSendTimer, SIGNAL(timeout()), this, SLOT(reSendCmd()));
}

TestForm02::~TestForm02()
{
    delete ui;
}

void TestForm02::startTest()
{
    count = 0;
    reSendTimer.start(1000);
}

void TestForm02::prepareClose()
{
    if (reSendTimer.isActive()) {
        reSendTimer.stop();
    }
    QTimer::singleShot(100, this, [=]() {
        emit readyToBeDeleted();
    });
}

void TestForm02::reSendCmd(void)
{
    qDebug() << "TestForm02::reSendCmd";
    static int toggle = 1;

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
