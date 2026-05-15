#ifndef TESTITEM_3FORM_H
#define TESTITEM_3FORM_H

#include "testform.h"
#include <QTimer>

namespace Ui {
class TestItem03Form;
}

class TestItem03Form : public TestForm
{
    Q_OBJECT

public:
    explicit TestItem03Form(QWidget *parent = nullptr);
    ~TestItem03Form();
    void startTest() override;
    void prepareClose() override;

public slots:
    void reSendCmd(void);

private:
    Ui::TestItem03Form *ui;
    QTimer reSendTimer;
};

#endif // TESTITEM_3FORM_H
