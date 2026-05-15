#ifndef TESTITEM_2FORM_H
#define TESTITEM_2FORM_H

#include "testform.h"
#include <QTimer>

namespace Ui {
class TestItem02Form;
}

class TestItem02Form : public TestForm
{
    Q_OBJECT

public:
    explicit TestItem02Form(QWidget *parent = nullptr);
    ~TestItem02Form();
    void startTest() override;
    void prepareClose() override;

public slots:
    void reSendCmd(void);

private:
    Ui::TestItem02Form *ui;
    QTimer reSendTimer;
    int count;
};

#endif // TESTITEM_2FORM_H
