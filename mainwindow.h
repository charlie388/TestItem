#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include "testitem.h"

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

    void startTestGo();
    void stopTestGo();
    void editItems(bool enable);
    void checkAllResult();
    void testResult(bool result);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void movetoNextItem();
    void onCheckAllClicked(bool checked);
    void processPartialChcek();

private:
    void        showErrorMessageBox(QString str);
    void        creatTestItemDefCfg(QString path, TEST_INFO *pInfo, int Count);
    void        saveTestItemCfg();
    QString     getCVSFilePath(bool tempFile = false);
    void        writeCVSFile(bool result);

    Ui::MainWindow *ui;
    QString         strMode;
    QString         qCVSPath;
    QString         saveCurrent;  // device current
    QString         saveVoltage;  // device voltage
};
#endif // MAINWINDOW_H
