#ifndef TESTITEM_3FORM_H
#define TESTITEM_3FORM_H

#include "testform.h"
#include <QTimer>

namespace Ui {
class TestForm03;
}

class TestForm03 : public TestForm
{
    Q_OBJECT

public:
    explicit TestForm03(QWidget *parent = nullptr);
    ~TestForm03();
    void startTest() override;
    void prepareClose() override;

public slots:
    void reSendCmd(void);

private:
    Ui::TestForm03 *ui;
    QTimer reSendTimer;
};

#endif // TESTITEM_3FORM_H
