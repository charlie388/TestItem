#ifndef TESTITEM_H
#define TESTITEM_H

#include "testform/testform.h"

namespace Ui {
class TestItem;
}

typedef struct S_TEST_TABLE_ {
    TEST_WAY                            testWay;
    QString                             iniKey; // The key for ini file format should only contain alphabet and number.
    QString                             title;
    std::function<TestForm*(QWidget*)>   formFactory;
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
    void clearResult();
    TEST_RESULT getResult();
    void maskRaise();
    void maskLower();
    TEST_INFO    m_info;

public slots:
    void setResult(TEST_RESULT result);

signals:
    void movetoNextItem();
    void processPartialChcek();

private slots:
    void on_ng_Button_clicked();
    void on_pass_Button_clicked();

    void on_checkBox_clicked(bool checked);

private:
    Ui::TestItem *ui;
    TEST_RESULT  m_result;
};

#endif // TESTITEM_H
