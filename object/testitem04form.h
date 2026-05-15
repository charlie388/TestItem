#ifndef TESTITEM_4FORM_H
#define TESTITEM_4FORM_H

#include "testform.h"
#include <QTimer>

namespace Ui {
class TestItem04Form;
}

class TestItem04Form : public TestForm
{
    Q_OBJECT

public:
    explicit TestItem04Form(QWidget *parent = nullptr);
    ~TestItem04Form();
    void startTest() override;
    void prepareClose() override;

public slots:
    void reSendCmd(void);

private:
    Ui::TestItem04Form *ui;
    QTimer reSendTimer;
    int count;
};

#endif // TESTITEM_4FORM_H
