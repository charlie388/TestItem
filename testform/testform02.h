#ifndef TESTITEM_2FORM_H
#define TESTITEM_2FORM_H

#include "testform.h"
#include <QTimer>

namespace Ui {
class TestForm02;
}

class TestForm02 : public TestForm
{
    Q_OBJECT

public:
    explicit TestForm02(QWidget *parent = nullptr);
    ~TestForm02();
    void startTest() override;
    void prepareClose() override;

public slots:
    void reSendCmd(void);

private:
    Ui::TestForm02 *ui;
    QTimer reSendTimer;
    int count;
};

#endif // TESTITEM_2FORM_H
