#ifndef TESTFORM_H
#define TESTFORM_H

#include <QWidget>

class TestForm : public QWidget {
    Q_OBJECT
public:
    explicit TestForm(QWidget *parent = nullptr) : QWidget(parent) {}
    virtual ~TestForm() {}
    virtual void startTest() = 0;
    virtual void prepareClose() = 0;

signals:
    void readyToBeDeleted();
    void ng();
    void pass();
};

#endif // TESTFORM_H
