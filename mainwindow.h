#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include "testform/testitem01form.h"
#include "testform/testitem02form.h"
#include "testform/testitem03form.h"
#include "testform/testitem04form.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    void startTest();
    void stopTest();
    void editItems(bool enable);
    void checkAllResult();
    void testResult(bool result);
    void setTestItemResult(bool result, int sleepTime /*= 0*/);
    TestItem01Form testItem01Form;
    TestItem02Form testItem02Form;
    TestItem03Form testItem03Form;
    TestItem04Form testItem04Form;

private slots:
    void movetoNextItem(int index);
    void reviewItem(int index);
    void on_listWidget_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);
    void on_checkAll_clicked(bool checked);
    void processPartialChcek();
    void on_pbStartTest_clicked();
    void on_pbStopTest_clicked();
    void ng();
    void pass();

private:
    Ui::MainWindow *ui;
    bool m_isInternalCodeChange = false;
};
#endif // MAINWINDOW_H
