#include "testform03.h"
#include "ui_testform03.h"

TestForm03::TestForm03(QWidget *parent)
    : TestForm(parent)
    , ui(new Ui::TestForm03)
{
    ui->setupUi(this);
    connect(&reSendTimer, SIGNAL(timeout()), this, SLOT(reSendCmd()));
}

TestForm03::~TestForm03()
{
    delete ui;
}

void TestForm03::startTest()
{
    reSendTimer.start(1000);
}

void TestForm03::prepareClose()
{
    if (reSendTimer.isActive()) {
        reSendTimer.stop();
    }
    QTimer::singleShot(100, this, [=]() {
        emit readyToBeDeleted();
    });
}

void TestForm03::reSendCmd(void)
{
    qDebug() << "TestForm03::reSendCmd";
    static int toggle = 1;
    if(toggle != 0) {
        toggle = 0;
        ui->label->setText("TestItem3");
    } else {
        toggle = 1;
        ui->label->setText("TestItem03");
    }
}
