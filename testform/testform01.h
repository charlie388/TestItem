#ifndef TESTITEM_1FORM_H
#define TESTITEM_1FORM_H

#include "testform.h"
#include <QTimer>

namespace Ui {
class TestForm01;
}

class TestForm01 : public TestForm
{
    Q_OBJECT

public:
    explicit TestForm01(QWidget *parent = nullptr);
    ~TestForm01();
    void startTest() override;
    void prepareClose() override;

public slots:
    void reSendCmd(void);

private:
    Ui::TestForm01 *ui;
    QTimer reSendTimer;
};

#endif // TESTITEM_1FORM_H
