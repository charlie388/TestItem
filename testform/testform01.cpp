#include "testform01.h"
#include "ui_testform01.h"

TestForm01::TestForm01(QWidget *parent)
    : TestForm(parent)
    , ui(new Ui::TestForm01)
{
    ui->setupUi(this);
    connect(&reSendTimer, SIGNAL(timeout()), this, SLOT(reSendCmd()));
}

TestForm01::~TestForm01()
{
    delete ui;
}

void TestForm01::startTest()
{
    reSendTimer.start(1000);
}

void TestForm01::prepareClose()
{
    if (reSendTimer.isActive()) {
        reSendTimer.stop();
    }
    QTimer::singleShot(100, this, [=]() {
        emit readyToBeDeleted();
    });
}

void TestForm01::reSendCmd(void)
{
    qDebug() << "TestForm01::reSendCmd";
    static int toggle = 1;
    if(toggle != 0) {
        toggle = 0;
        ui->label->setText("TestItem1");
    } else {
        toggle = 1;
        ui->label->setText("TestItem01");
    }
}
