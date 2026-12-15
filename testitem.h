#ifndef TESTITEM_H
#define TESTITEM_H

#include "testform/testform.h"

namespace Ui {
class TestItem;
}

typedef enum{
    E_NONE     = 0,
    E_PASS     = 1,
    E_NG
}TEST_RESULT;

typedef enum{
    E_MANUAL,
    E_AUTO
}TEST_WAY;

typedef struct S_TEST_TABLE_ {
    TEST_WAY      testWay;
    QString       title;
    TestForm      *pTestForm;
}TEST_INFO;

class TestItem : public QWidget
{
    Q_OBJECT

public:
    explicit TestItem(QWidget *parent = nullptr);
    ~TestItem();

    void setCheckBoxEnabled(bool enable);
    bool isChecked();
    void setChecked(bool bCheck);
    void setTestInfo(TEST_INFO &info);
    void setSelected(bool select);
    void setResult(TEST_RESULT result);
    void clearResult();
    TEST_RESULT getResult();
    void setIndex(int index);
    int getIndex();
    void maskRaise();
    void maskLower();
    TEST_INFO    m_info;

signals:
    void movetoNextItem(int index);
    void reviewItem(int index);
    void processPartialChcek();

private slots:
    void on_ng_Button_clicked();
    void on_pass_Button_clicked();
    void on_mask_Button_clicked();

    void on_checkBox_clicked(bool checked);

private:
    Ui::TestItem *ui;
    TEST_RESULT  m_result;
    int index;
    bool reviewable;
};

#endif // TESTITEM_H
