#ifndef TESTFORM_H
#define TESTFORM_H

#include <QWidget>
#include "../factory_format.h"

class TestForm : public QWidget {
    Q_OBJECT
public:
    explicit TestForm(QWidget *parent = nullptr) : QWidget(parent) {}
    virtual ~TestForm() {}
    virtual void startTest() = 0;
    virtual void prepareClose() = 0;

signals:
    void readyToBeDeleted();
    void setResult(TEST_RESULT result);
};

#endif // TESTFORM_H
