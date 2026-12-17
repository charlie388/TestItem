#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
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
    void        creatTestItemDefCfg(const QString& path, const std::vector<TEST_INFO>& infoList);
    void        saveTestItemCfg();
    QString     getCVSFilePath(bool tempFile = false);
    void        writeCVSFile(bool result);

    Ui::MainWindow *ui;
    QString         strMode;
    QString         qCVSPath;
    QString         saveCurrent;  // device current
    QString         saveVoltage;  // device voltage

    std::vector<TEST_INFO> testTable;
    TestForm *currentTestForm = nullptr;
};
#endif // MAINWINDOW_H
