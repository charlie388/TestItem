#ifndef TESTITEM_4FORM_H
#define TESTITEM_4FORM_H

#include "testform.h"
#include <QTimer>

namespace Ui {
class TestForm04;
}

class TestForm04 : public TestForm
{
    Q_OBJECT

public:
    explicit TestForm04(QWidget *parent = nullptr);
    ~TestForm04();
    void startTest() override;
    void prepareClose() override;

public slots:
    void reSendCmd(void);

private:
    Ui::TestForm04 *ui;
    QTimer reSendTimer;
    int count;
};

#endif // TESTITEM_4FORM_H
