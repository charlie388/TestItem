#ifndef TESTITEM_H
#define TESTITEM_H

#include "testform/testform.h"

typedef struct S_TEST_TABLE_ {
    bool                                 checkBoxEnabled;
    bool                                 checked;
    QString                              title;
    TEST_WAY                             testWay;
    TEST_RESULT                          testResult;
    std::function<TestForm*(QWidget*)>   formFactory;
}TEST_INFO;
Q_DECLARE_METATYPE(TEST_INFO*)

namespace Ui {
class TestItem;
}

class TestItem : public QWidget
{
    Q_OBJECT

public:
    explicit TestItem(QWidget *parent = nullptr);
    ~TestItem();

    void setCheckBoxEnabled(bool enable);
    bool isChecked();
    void setChecked(bool bCheck);
    void setTestInfo(TEST_INFO *info);
    void setSelected(bool select);
    void clearResult();
    TEST_RESULT getResult();
    TEST_INFO    *m_info;

public slots:
    void setResult(TEST_RESULT result);

signals:
    void movetoNextItem(TEST_RESULT result);
    void checkProc(bool checked);

private slots:
    void onNg_ButtonClicked();
    void onPass_ButtonClicked();
    void onCheckBoxClicked(bool checked);

private:
    Ui::TestItem *ui;
};

#endif // TESTITEM_H
