#ifndef TESTITEM_1FORM_H
#define TESTITEM_1FORM_H

#include "testform.h"
#include <QTimer>

namespace Ui {
class TestItem01Form;
}

class TestItem01Form : public TestForm
{
    Q_OBJECT

public:
    explicit TestItem01Form(QWidget *parent = nullptr);
    ~TestItem01Form();
    void startTest() override;
    void prepareClose() override;

public slots:
    void reSendCmd(void);

private:
    Ui::TestItem01Form *ui;
    QTimer reSendTimer;
};

#endif // TESTITEM_1FORM_H
