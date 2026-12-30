#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <QSerialPort>
#include <QTimer>
#include "testitem.h"
#include "testform/infoform.h"
#include "config.h"

class ReorderableStandardItemModel : public QStandardItemModel {
public:
    enum CustomRole {
        DataPtrRole = Qt::UserRole + 1
    };

    using QStandardItemModel::QStandardItemModel;

    Qt::ItemFlags flags(const QModelIndex &index) const override {
        Qt::ItemFlags defaultFlags = QStandardItemModel::flags(index);
        if (index.isValid()) {
            // 允許拖起，但不允許直接疊在別的項目上（避免合併覆蓋）
            return (defaultFlags | Qt::ItemIsDragEnabled) & ~Qt::ItemIsDropEnabled;
        }
        // 只允許放在項目之間的縫隙
        return defaultFlags | Qt::ItemIsDropEnabled;
    }

    Qt::DropActions supportedDropActions() const override {
        return Qt::MoveAction;
    }
};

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

    void setSerialPort(QString str);
    void setOperator(QString str);
    void startTest();
    void startTestGo();
    void stopTestGo();
    void checkAllResult();
    void testResult(bool result);
    InfoForm infoForm;

private slots:
    void onActionTestItemCookTriggered(bool checked);
    void onCheckAllClicked(bool checked);
    void onMovetoNextItem(TEST_RESULT result);
    void onCheckProc(bool isChecked);
    void OnFirstInitalWindow();
    void onActionSerial_PortTriggered();
    void onSerialno_valueClicked();
    void readyReadSlot();
    void readyReadSlotCUR();
    void curSendCommand();

private:
    void        showErrorMessageBox(QString str);
    QByteArray  getCommand(uint8_t opCode, char *pData, int len);
    bool    parseResponse(QByteArray &uartData);
    void    openSerialPortCUR();
    void    bindRowWidget(int row);
    void    saveTestConfig(const QString &filePath);
    void    loadTestConfig(const QString &filePath);
    QString getCVSFilePath(bool tempFile = false);
    void    writeCVSFile(bool result);

    Ui::MainWindow *ui;
    QSerialPort     serialPortFAC;
    QSerialPort     serialPortCUR; // for current tool
    Config          cfg;

    QTimer          curSendTimer;
    QTimer          chkFwVerTimer;

    QByteArray      sendData;
    QByteArray      receivedData;

    QString         strMode;
    QString         qCVSPath;
    QString         saveCurrent;  // device current
    QString         saveVoltage;  // device voltage

    QList<TEST_INFO*> testTable;
    QList<QString>    saveTableTitle;
    TestForm *currentTestForm = nullptr;
    ReorderableStandardItemModel *model;
    bool m_isCookMode = false; // 記錄目前是否允許操作 listView
};
#endif // MAINWINDOW_H
