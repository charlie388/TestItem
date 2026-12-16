#include "testform04.h"
#include "object/ui_testform04.h"
#include "ui_testform04.h"

TestForm04::TestForm04(QWidget *parent)
    : TestForm(parent)
    , ui(new Ui::TestForm04)
{
    ui->setupUi(this);
    connect(&reSendTimer, SIGNAL(timeout()), this, SLOT(reSendCmd()));
}

TestForm04::~TestForm04()
{
    delete ui;
}

void TestForm04::startTest()
{
    count = 0;
    reSendTimer.start(1000);
}

void TestForm04::prepareClose()
{
    if (reSendTimer.isActive()) {
        reSendTimer.stop();
    }
    QTimer::singleShot(100, this, [=]() {
        emit readyToBeDeleted();
    });
}

void TestForm04::reSendCmd(void)
{
    qDebug() << "TestForm04::reSendCmd";
    static int toggle = 1;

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
