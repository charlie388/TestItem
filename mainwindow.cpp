#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "serialportdialog.h"
#include "inputdeviceiddialog.h"
#include <QMessageBox>
#include <QJsonArray>
#include <QJsonObject>
#include <QFileInfo>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include "testform/testform01.h"
#include "testform/testform02.h"
#include "testform/testform03.h"
#include "testform/testform04.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pbStartTest, &QPushButton::clicked, this, [this](){
        startTestGo();
    });
    connect(ui->pbStopTest, &QPushButton::clicked, this, [this](){
        stopTestGo();
    });
    connect(ui->actionSerial_Port, &QAction::triggered, this, &MainWindow::onActionSerial_PortTriggered);
    connect(ui->actionTestItemCook, &QAction::triggered, this, &MainWindow::onActionTestItemCookTriggered);
    connect(ui->actionVersion, &QAction::triggered, this, [this]() {
        QMessageBox::about(this, "關於版本", "軟體版本："+QString::number(MAJOR_VERSION)+ "."+ \
                                                 QString::number(MINOR_VERSION)+ "."+ \
                                                 QString::number(BUILD_VERSION) );
    });
    connect(ui->actionQt_Version, &QAction::triggered, qApp, &QApplication::aboutQt);
    connect(ui->serialno_value, &QPushButton::clicked, this, &MainWindow::onSerialno_valueClicked);

    strMode = cfg.getCfgValue("user","mode");
    this->setWindowTitle(strMode + QString(" ") + \
                         this->windowTitle()+ " V" + QString::number(MAJOR_VERSION)+ "."+ \
                         QString::number(MINOR_VERSION)+ "."+ \
                         QString::number(BUILD_VERSION));
    ui->station_value->setText(cfg.getCfgValue("user", "station"));

    /**************************** Test Item Setting Start ***********************************************/
    connect(ui->checkAll, &QCheckBox::clicked, this, &MainWindow::onCheckAllClicked);
    model = new ReorderableStandardItemModel(ui->listView);
    ui->listView->setModel(model);

    // 若是testForm有emit setResult(E_PASS) or setResult(E_NG)，就是E_AUTO。反之則為E_MANUAL
    // title 每項要唯一，不然存檔會亂掉
    testTable = {
        new TEST_INFO{false, true, tr("輸入電源 / ACC ON"),              E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //01
        new TEST_INFO{false, true, tr("耗電流"),                         E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //02
        new TEST_INFO{false, true, tr("版本資訊"),                       E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //03
        new TEST_INFO{false, true, tr("系統/語言/時區設定"),               E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //04
        new TEST_INFO{false, true, tr("MAC碼比對"),                      E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //05
        new TEST_INFO{false, true, tr("ACC OFF"),                       E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //06
        new TEST_INFO{false, true, tr("攝影機Live影像/聲音"),              E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //07
        new TEST_INFO{false, true, tr("SOC編解碼影像/聲音"),               E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //08
        new TEST_INFO{false, true, tr("輸出影像(VGA/CVBS/AHD)"),          E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //09
        new TEST_INFO{false, true, tr("SSD 1 讀寫"),                     E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //10
        new TEST_INFO{false, true, tr("SSD 2 讀寫"),                     E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //11
        new TEST_INFO{false, true, tr("SD 讀寫"),                        E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //12
        new TEST_INFO{false, true, tr("USB 前 讀寫"),                     E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //13
        new TEST_INFO{false, true, tr("USB 後上 讀寫"),                   E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //14
        new TEST_INFO{false, true, tr("USB 後下 讀寫"),                   E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //15
        new TEST_INFO{false, true, tr("系統時間(RTC)"),                   E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //16
        new TEST_INFO{false, true, tr("GPS接收 Tx/Rx"),                   E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //17
        new TEST_INFO{false, true, tr("GPS電源輸出"),                     E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //18
        new TEST_INFO{false, true, tr("G-SENSOR晃動測試"),                E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //19
        new TEST_INFO{false, true, tr("G-SENSOR靜止測試"),                E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //20
        new TEST_INFO{false, true, tr("4G連線"),                          E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //21
        new TEST_INFO{false, true, tr("LAN"),                            E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //22
        new TEST_INFO{false, true, tr("SPEED Emitter follower"),         E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //23
        new TEST_INFO{false, true, tr("SPEED Open Collector"),           E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //24
        new TEST_INFO{false, true, tr("SPEED Open Collector電壓值"),      E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //25
        new TEST_INFO{false, true, tr("ENGINE RPM Emitter follower"),    E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //26
        new TEST_INFO{false, true, tr("ENGINE RPM Open Collector"),      E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //27
        new TEST_INFO{false, true, tr("ENGINE RPM Open Collector電壓值"), E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //28
        new TEST_INFO{false, true, tr("LED燈號"),                         E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //29
        new TEST_INFO{false, true, tr("IR接收 (前面、延長線、Indicator)"),  E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //30
        new TEST_INFO{false, true, tr("CAN BUS"),                        E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //31
        new TEST_INFO{false, true, tr("Trigger輸入 (8組)"),               E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //32
        new TEST_INFO{false, true, tr("Key Lock"),                       E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //33
        new TEST_INFO{false, true, tr("Panic 輸入"),                      E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //34
        new TEST_INFO{false, true, tr("COM NC/NO"),                      E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //35
        new TEST_INFO{false, true, tr("Do輸出 (4組)"),                    E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //36
        new TEST_INFO{false, true, tr("D-Sub RS-232 Tx/Rx"),             E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //37
        new TEST_INFO{false, true, tr("DC12V Out輸出"),                   E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //38
        new TEST_INFO{false, true, tr("蜂鳴器輸出"),                       E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //39
        new TEST_INFO{false, true, tr("VDET電壓偵測"),                     E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }}, //40
        new TEST_INFO{false, true, tr("金電容供電"),                       E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }}, //41
        };

    saveTableTitle.clear();
    saveTableTitle.reserve(testTable.size());
    for (const TEST_INFO *info : std::as_const(testTable)) {
        if (info != nullptr) {
            saveTableTitle.append(info->title);
        }
    }

    loadTestConfig(QCoreApplication::applicationDirPath() + "/cfg/testitem.json");

    for (int i = 0; i < testTable.size(); ++i) {
        auto *item = new QStandardItem();
        item->setData(reinterpret_cast<quintptr>(testTable[i]), ReorderableStandardItemModel::DataPtrRole);
        model->appendRow(item);
        bindRowWidget(i);
    }

    onActionTestItemCookTriggered(false); // slot funtion, m_isCookMode=false
    onCheckProc(testTable[0]->checked); // slot funtion

    connect(model, &QAbstractItemModel::rowsInserted, this, [this]() {
        QTimer::singleShot(0, this, [this]() {
            for (int r = 0; r < model->rowCount(); ++r) {
                if (!ui->listView->indexWidget(model->index(r, 0))) {
                    qDebug() << "bindRowWidget " << r;
                    bindRowWidget(r);
                }
            }
            onActionTestItemCookTriggered(true); // slot funtion, m_isCookMode=true
        });
    });
    /**************************** Test Item Setting End   ***********************************************/

    connect(&curSendTimer, &QTimer::timeout, this, &MainWindow::curSendCommand);
    openSerialPortCUR();  // get voltage current port
    saveCurrent = QString("");  // device current
    saveVoltage = QString("");  // device voltage

    infoForm.setNotice("Test is Ready");
    ui->vContainerLayout->addWidget(&infoForm);
    infoForm.show();

    chkFwVerTimer.setSingleShot(true);
    connect(&chkFwVerTimer, &QTimer::timeout, this, [this]() {
        infoForm.setNotice("通訊未回應，請檢查連接，重新接上電源，\n"
                           "等待PWR燈號恆亮，\n"
                           "並重新啟動測試(點擊\"製程序號\"內容)\n");
        ui->vContainerLayout->addWidget(&infoForm);
        infoForm.show();
    });

    QTimer::singleShot(1500, this, &MainWindow::OnFirstInitalWindow);
}

MainWindow::~MainWindow()
{
    qDeleteAll(testTable);
    testTable.clear();

    cfg.setCfgValue("user",       "id",  ui->operator_value->text());
    cfg.setCfgValue("SerialPort", "com", ui->serialport_value->text());

    if (serialPortFAC.isOpen())
    {
        cfg.setCfgValue("SerialPort", "baudRate",    QString::number(serialPortFAC.baudRate()));
        cfg.setCfgValue("SerialPort", "dataBits",    QString::number(serialPortFAC.dataBits()));
        cfg.setCfgValue("SerialPort", "stopBits",    QString::number(serialPortFAC.stopBits()));
        cfg.setCfgValue("SerialPort", "parity",      QString::number(serialPortFAC.parity()));
        cfg.setCfgValue("SerialPort", "flowControl", QString::number(serialPortFAC.flowControl()));

        serialPortFAC.close();
    }

    if (serialPortCUR.isOpen())
    {
        serialPortCUR.close();
    }

    delete ui;
}

void MainWindow::setSerialPort(QString str)
{
    if (!serialPortFAC.isOpen())
    {
        serialPortFAC.setPortName(str);

        // baud rate
        serialPortFAC.setBaudRate(cfg.getCfgValue("SerialPort", "baudRate").toUInt());

        // data bits
        serialPortFAC.setDataBits(QSerialPort::DataBits(cfg.getCfgValue("SerialPort", "dataBits").toUInt()));

        // stop bits
        serialPortFAC.setStopBits(QSerialPort::StopBits(cfg.getCfgValue("SerialPort", "stopBits").toUInt()));

        // parity
        serialPortFAC.setParity(QSerialPort::Parity(cfg.getCfgValue("SerialPort", "parity").toUInt()));

        // flow control
        serialPortFAC.setFlowControl(QSerialPort::FlowControl(cfg.getCfgValue("SerialPort", "flowControl").toUInt()));

        qDebug() << "portName:" << serialPortFAC.portName();
        qDebug() << "baudRate:" <<  serialPortFAC.baudRate();
        qDebug() << "dataBits:" <<  serialPortFAC.dataBits();
        qDebug() << "stopBits:" <<  serialPortFAC.stopBits();
        qDebug() << "parity:" <<  serialPortFAC.parity();
        qDebug() << "flowControl:" <<  serialPortFAC.flowControl();

        if (serialPortFAC.open(QIODevice::ReadWrite))
        {
            serialPortFAC.clear(); // Flush HW buffer
            receivedData.clear();  // Flush SW buffer
            connect(&serialPortFAC, &QSerialPort::readyRead, this, &MainWindow::readyReadSlot);
            ui->serialport_value->setText(serialPortFAC.portName());
        }
    }
}

void MainWindow::setOperator(QString str)
{
    ui->operator_value->setText(str);
}

void MainWindow::startTest()
{
    if (!serialPortFAC.isOpen())
    {
        showErrorMessageBox(tr("Serial port is not available?"));
        return;
    }

    saveCurrent = QString("");  // device current
    saveVoltage = QString("");  // device voltage

    InputDeviceIDDialog dialog;
    if (QDialog::Accepted == dialog.exec()) {
        ui->serialno_value->setText(dialog.deviceID());
        ui->fwver_value->setText(tr("Not connected"));

        if (sendData.length())
            sendData.clear();

        sendData = getCommand(E_OP_GET_FAC_FWVER, NULL, 0);
        serialPortFAC.write(sendData);

        // ui->stackedWidget->setCurrentIndex(0);
        chkFwVerTimer.start(1000); // it's oneshot timer

    }
}

void MainWindow::startTestGo()
{
    ui->result_value->setText("");
    int i = 0;
    int count = model->rowCount();

    for (i=0; i<count; i++) {
        QModelIndex idx = model->index(i, 0);
        if (auto *testItem = qobject_cast<TestItem*>(ui->listView->indexWidget(idx))) {
            testItem->clearResult();
        }
    }

    ui->vContainerLayout->removeWidget(&infoForm);
    infoForm.hide();
    for(i=0; i<count; i++) {
        QModelIndex idx = model->index(i, 0);
        auto *testItem = qobject_cast<TestItem*>(ui->listView->indexWidget(idx));

        if (testItem && testItem->isChecked()) {
            testItem->setSelected(true);
            ui->listView->selectionModel()->select(idx, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
            ui->listView->scrollTo(idx, QAbstractItemView::EnsureVisible);
            ui->listView->selectionModel()->setCurrentIndex(idx, QItemSelectionModel::NoUpdate); //for update ui->listView->currentIndex()
            qDebug() << "startTestGo " << testItem->m_info->title;

            currentTestForm = testTable[i]->formFactory(this);
            if (currentTestForm != nullptr) {
                ui->vContainerLayout->addWidget(currentTestForm);
                connect(currentTestForm,  &TestForm::setResult, testItem, &TestItem::setResult);
                currentTestForm->startTest();
            }
            break;
        }
    }

    if(i>=count) {
        stopTestGo();
    }
}

void MainWindow::stopTestGo()
{
    int count = model->rowCount();
    for(int i=0; i<count; i++) {
        QModelIndex idx = model->index(i, 0);
        auto *testItem = qobject_cast<TestItem*>(ui->listView->indexWidget(idx));
        if (testItem && testItem->isChecked() && (testItem->getResult()==E_NONE)) {
            testItem->setSelected(false);
            qDebug() << "stopTestGo " << testItem->m_info->title;

            if (currentTestForm != nullptr) {
                QEventLoop loop;
                connect(currentTestForm, &TestForm::readyToBeDeleted, &loop, &QEventLoop::quit);
                currentTestForm->prepareClose();
                loop.exec();
            }
            break;
        }
    }

    ui->listView->clearSelection();
    if (currentTestForm != nullptr) {
        ui->vContainerLayout->removeWidget(currentTestForm);
        currentTestForm->deleteLater();
        currentTestForm = nullptr;
    }

    infoForm.setNotice("Test was Finished");
    ui->vContainerLayout->addWidget(&infoForm);
    infoForm.show();
}


void MainWindow::checkAllResult()
{
    for (int i=0; i<testTable.count(); i++) {
        if(testTable[i]->checked && testTable[i]->testResult != E_PASS) {
            ui->result_value->setStyleSheet("QLabel { background:snow; color:red; border-width: 2px; border-style: solid; border-color:LightGray;}");
            ui->result_value->setText("NG");
            testResult(false);
            return;
        }
    }

    ui->result_value->setStyleSheet("QLabel { background:snow; color:green; border-width: 2px; border-style: solid; border-color:LightGray;}");
    ui->result_value->setText("PASS");
    testResult(true);
}

void MainWindow::testResult(bool result)
{
    // add result item
    ui->resultwidget->addResultItem(QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss"),
                                    /*ui->serialno_value->text(),*/ QString("A123456789012"),
                                    result);

    writeCVSFile(result);

    stopTestGo();
    QTimer::singleShot(0, this, &MainWindow::startTest);
}

//private slots:

void MainWindow::onActionTestItemCookTriggered(bool checked)
{
    m_isCookMode = checked;

    if (checked && serialPortFAC.isOpen()) {
        ui->actionTestItemCook->setChecked(false);

        QMessageBox msgBox;
        msgBox.setWindowTitle(tr("訊息"));
        msgBox.setText(tr("請先斷開連線!!!"));
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
        return;
    }

    ui->listView->setDragDropMode(QAbstractItemView::InternalMove);
    ui->listView->setDefaultDropAction(Qt::MoveAction);

    ui->listView->setSelectionMode(checked ? QAbstractItemView::SingleSelection
                                           : QAbstractItemView::NoSelection);

    ui->listView->setDragEnabled(checked);
    ui->listView->setAcceptDrops(checked);
    ui->listView->setDropIndicatorShown(checked);

    ui->listView->setFocusPolicy(Qt::NoFocus); // 關閉焦點，防止出現虛線框
    if (checked) {
        ui->listView->setStyleSheet(
            "QListView::item:selected { background: transparent; }"
            "QListView::disabled:hover {background: transparent;}"
            "QListView::item:!selected:hover {background: transparent;}"
            "QListView::item:disabled {background: transparent;}"
        );
    } else {
        ui->listView->setStyleSheet(
            "QListView::item:selected {background: LightSkyBlue;}"
            "QListView::disabled:hover {background: transparent;}"
            "QListView::item:!selected:hover {background: transparent;}"
            "QListView::item:disabled {background: transparent;}"
        );

        QList<TEST_INFO*> syncedTable;
        syncedTable.reserve(model->rowCount());

        for (int r = 0; r < model->rowCount(); ++r) {
            QModelIndex idx = model->index(r, 0);
            quintptr ptrVal = idx.data(ReorderableStandardItemModel::DataPtrRole).value<quintptr>();
            if (auto *info = reinterpret_cast<TEST_INFO*>(ptrVal)) {
                // info->checkBoxEnabled = false;
                syncedTable.append(info);
            }
        }
        testTable = std::move(syncedTable);

        QString configPath = QCoreApplication::applicationDirPath() + "/cfg/testitem.json";
        saveTestConfig(configPath);

        ui->listView->clearSelection();
    }

    ui->pbStartTest->setDisabled(checked);
    ui->pbStopTest->setDisabled(checked);
    ui->checkAll->setEnabled(checked);
    for (int r = 0; r < model->rowCount(); ++r) {
        QModelIndex idx = model->index(r, 0);
        if (auto *testItem = qobject_cast<TestItem*>(ui->listView->indexWidget(idx))) {
            testItem->setCheckBoxEnabled(checked);
        }
    }
}

void MainWindow::onCheckAllClicked(bool checked)
{
    Qt::CheckState state = Qt::Checked;
    if(checked) {
        state = Qt::Checked;
    } else {
        state = Qt::Unchecked;
    }

    for (int r = 0; r < model->rowCount(); ++r) {
        QModelIndex idx = model->index(r, 0);
        if (auto *testItem = qobject_cast<TestItem*>(ui->listView->indexWidget(idx))) {
            testItem->setChecked(checked);
        }
    }

    ui->checkAll->setCheckState(state);
}

void MainWindow::onMovetoNextItem(TEST_RESULT result)
{
    // int currentRow = -1;
    // for (int r = 0; r < model->rowCount(); ++r) {
    //     if (ui->listView->indexWidget(model->index(r, 0)) == sender()) {
    //         currentRow = r;
    //         break;
    //     }
    // }
    // QModelIndex idx = model->index(currentRow, 0);
    auto idx = ui->listView->currentIndex();
    int currentRow = idx.row();

    if (auto *testItem = qobject_cast<TestItem*>(ui->listView->indexWidget(idx))) {
        testItem->setSelected(false);
    }
    qDebug() << "pPreviousItem " << testTable[currentRow]->title;

    if (currentTestForm != nullptr) {
        // 使用 Qt::SingleShotConnection (Qt 6+) 確保只觸發一次，並避免阻塞主執行緒
        connect(currentTestForm, &TestForm::readyToBeDeleted, this, [this, currentRow]() {

            int count = model->rowCount();
            int i;
            for (i=currentRow+1; i<count; i++) {
                if (testTable[i]->checked) {
                    QModelIndex idx = model->index(i, 0);
                    auto *testItem = qobject_cast<TestItem*>(ui->listView->indexWidget(idx));
                    if (testItem) {
                        testItem->setSelected(true);
                        ui->listView->selectionModel()->select(idx, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
                        ui->listView->scrollTo(idx, QAbstractItemView::EnsureVisible);
                        ui->listView->selectionModel()->setCurrentIndex(idx, QItemSelectionModel::NoUpdate); //for update ui->listView->currentIndex()
                    }
                    qDebug() << "pCurrentItem " << testTable[i]->title;

                    if (currentTestForm != nullptr) {
                        ui->vContainerLayout->removeWidget(currentTestForm);
                        currentTestForm->deleteLater();
                        currentTestForm = nullptr;
                    }

                    currentTestForm = testTable[i]->formFactory(this);
                    if (currentTestForm != nullptr) {
                        ui->vContainerLayout->addWidget(currentTestForm);
                        connect(currentTestForm,  &TestForm::setResult, testItem, &TestItem::setResult);
                        currentTestForm->startTest();
                    }
                    break;
                }
            }

            if(i>=count) {
                checkAllResult();
            }

        }, Qt::SingleShotConnection);
        currentTestForm->prepareClose();
    }
}

void MainWindow::onCheckProc(bool isChecked)
{
    if (testTable.isEmpty()) return;

    QSignalBlocker blocker(ui->checkAll); // 暫時阻斷信號，避免觸發 stateChanged

    bool allSame = true;
    for (int i = 0; i < testTable.count(); ++i) {
        if (testTable[i]->checked != isChecked) {
            allSame = false;
            break;
        }
    }

    if (!allSame) {
        ui->checkAll->setCheckState(Qt::PartiallyChecked);
    } else {
        ui->checkAll->setCheckState(isChecked ? Qt::Checked : Qt::Unchecked);
    }
}


void MainWindow::OnFirstInitalWindow()
{
    startTest();

    ui->serialno_value->setEnabled(true);
}

void MainWindow::onActionSerial_PortTriggered()
{
    SerialPortDialog dialog(this);

    if (serialPortFAC.isOpen())
    {
        QMessageBox msgBox;
        msgBox.setWindowTitle(tr("訊息"));
        msgBox.setText(tr("斷開連線?"));
        msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);

        if (QMessageBox::Cancel == msgBox.exec())
            return;

        stopTestGo();
        serialPortFAC.close();
        ui->serialport_value->setText("");
    }

    if (ui->actionTestItemCook->isChecked())
    {   // 編輯測試項目中
        QMessageBox msgBox;
        msgBox.setWindowTitle(tr("Message"));
        msgBox.setText(tr("請關閉\n選單->設定->編輯測項"));
        msgBox.setStandardButtons(QMessageBox::Ok);

        if (QMessageBox::Ok == msgBox.exec())
            return;
    }

    if (QDialog::Accepted == dialog.exec())
    {
        if (dialog.openSerialPort(serialPortFAC))
        {
            connect(&serialPortFAC, &QSerialPort::readyRead, this, &MainWindow::readyReadSlot);
            ui->serialport_value->setText(serialPortFAC.portName());
            startTest();
        }
        else
        {
            QMessageBox msgBox;
            msgBox.setWindowTitle(tr("Message"));
            msgBox.setText(tr("SerialPort can not open"));
            msgBox.setStandardButtons(QMessageBox::Ok);
            msgBox.exec();
        }
    }
}

void MainWindow::onSerialno_valueClicked()
{
    startTest();
}

void MainWindow::readyReadSlot()
{
    QByteArray arr = serialPortFAC.readAll();
    // Debug: Print ALL received data
    if (!arr.isEmpty()) {
        // ui->textBrowser->append("Rx: " + arr.toHex());
    }

    receivedData.append(arr);

    // Process ALL packets in the buffer
    while (parseResponse(receivedData))
    {
        // Loop continues as long as a packet is successfully parsed and removed
    }

    // Safety: If buffer gets too huge (e.g. sync fail), clear it to prevent lag bomb
    if (receivedData.length() > 2048) {
        receivedData.clear();
    }

    if (arr.length())
        arr.clear();
}

void MainWindow::readyReadSlotCUR()
{   // read current&voltage data
    QByteArray arr = serialPortCUR.readAll();

    char* pdata = (char*)arr.data()+7; // head size 7

    double voltage = (double)((uint8_t)pdata[0]*16*16 + (uint8_t)pdata[1])/100;
    double current = (double)((uint8_t)pdata[2]*16*16 + (uint8_t)pdata[3])/1000;
    ui->voltage->setText(QString::number(voltage, 10, 2)+"V");
    ui->current->setText(QString::number(current, 10, 3)+"A");
}

void MainWindow::curSendCommand()
{
    qDebug() << "curSendCommand";
    if (serialPortCUR.isOpen())
    {
        /*temp[0] = 0x01;
        temp[1] = 0x03;
        temp[2] = 0x00;
        temp[3] = 0x09;
        temp[4] = 0x00;
        temp[5] = 0x04;
        temp[6] = 0x94;
        temp[7] = 0x0B;

        temp[0] = 0x01;
        temp[1] = 0x06;
        temp[2] = 0x00;
        temp[3] = 0x06;
        temp[4] = 0x00;
        temp[5] = 0x01;
        temp[6] = 0xA8;
        temp[7] = 0x0B;*/

        char temp[8];
        temp[0] = 0x01;
        temp[1] = 0x03;
        temp[2] = 0x00;
        temp[3] = 0x00;
        temp[4] = 0x00;
        temp[5] = 0x0A;
        temp[6] = 0xC5;
        temp[7] = 0xCD;

        QByteArray data;
        data.append(temp, sizeof(temp));

        serialPortCUR.write(data);
    }
}

//private:

void MainWindow::showErrorMessageBox(QString str)
{
    QMessageBox msgBox;
    msgBox.setWindowTitle(tr("訊息"));
    msgBox.setText(str);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();

    return;
}

QByteArray MainWindow::getCommand(uint8_t opCode, char *pData, int len)
{
    QByteArray arr;

    UART_HEAD head;
    memset(&head, 0, sizeof(head));

    head.startCode[0] = 0x57;
    head.startCode[1] = 0x34;
    head.opCode       = opCode;
    head.ack          = 0x00;
    head.length       = len;

    // ----- check sum -----
    char *pBuf = (char*)&head;
    for (int i=0; i<(int)(sizeof(UART_HEAD)-1); i++)
        head.checksum ^= pBuf[i];

    for (int i=0; i<len; i++)
        head.checksum ^= pData[i];
    // ----- check sum -----

    arr.append((char*)&head,  sizeof(head));
    arr.append((char*)pData, len);
    return  arr;
}

bool MainWindow::parseResponse(QByteArray &uartData)
{
    // Sync Loop: Find valid Start Code (0x57, 0x34)
    while (uartData.length() >= sizeof(UART_HEAD))
    {
        UART_HEAD *pHead = (UART_HEAD*)uartData.data();
        if (pHead->startCode[0] != 0x57 || pHead->startCode[1] != 0x34)
        {
            uartData.remove(0, 1); // Discard 1 byte (slide window)
            continue;
        }

        // Header Valid, Check Payload Length
        // Must cast to unsigned char first to prevent sign extension (frame length > 127 becoming huge unsigned int)
        if ((unsigned int)(unsigned char)pHead->length > (unsigned int)uartData.length()-sizeof(UART_HEAD))
        {
            return false; // Not enough data yet
        }

        break; // Valid Packet Found
    }

    if (uartData.length() < sizeof(UART_HEAD))
        return false;

    UART_HEAD *pHead = (UART_HEAD*)uartData.data();

    // ---- checksume ------
    char ChkSum = 0x0;

    for (int i=0; i<(int)sizeof(UART_HEAD)-1; i++)
        ChkSum ^= (unsigned char)uartData.at(i);

    for (int i= (int)sizeof(UART_HEAD); i< (int)sizeof(UART_HEAD) + pHead->length; i++)
        ChkSum ^= (unsigned char)uartData.at(i);

    if ((char)pHead->checksum != (char)ChkSum)
    {
        uartData.remove(0, pHead->length + sizeof(UART_HEAD));
        return false;
    }

    uartData.at(0);

    // --- 開始解析 --------
    switch (pHead->opCode)
    {
    case E_OP_GET_FAC_FWVER:
        chkFwVerTimer.stop();
        if (0x01 == pHead->ack) // 1: success 2: faile
        {
            FAC_VER_RSP* fac = (FAC_VER_RSP*)(uartData.data()+sizeof(UART_HEAD));
            ui->fwver_value->setText("V"+ QString::number(fac->ver[0]) + "." + \
                                     QString::number(fac->ver[1]) + "." + \
                                     QString::number(fac->ver[2]*0x100 + fac->ver[3]) );
            startTestGo();
        }
        else
        {
            ui->fwver_value->setText(tr("Not connected"));
            stopTestGo();
        }
        break;

    default:
        break;
    }

    uartData.remove(0, pHead->length + sizeof(UART_HEAD));
    return true;
}

void MainWindow::openSerialPortCUR()
{
    if (!serialPortCUR.isOpen())
    {
        serialPortCUR.setPortName(cfg.getCfgValue("SerialPortCUR", "com"));

        // baud rate
        serialPortCUR.setBaudRate(cfg.getCfgValue("SerialPortCUR", "baudRate").toUInt());

        qDebug() << "DC portName:" << serialPortCUR.portName();
        qDebug() << "DC baudRate:" <<  serialPortCUR.baudRate();

        if (serialPortCUR.open(QIODevice::ReadWrite))
        {
            connect(&serialPortCUR, &QSerialPort::readyRead, this, &MainWindow::readyReadSlotCUR);

            if (!curSendTimer.isActive())
                curSendTimer.start(1000);
        }
        else
        {
            showErrorMessageBox(tr("電流偵測串口無法連接"));
        }
    }
}

void MainWindow::bindRowWidget(int row)
{
    QModelIndex idx = model->index(row, 0);
    if (!idx.isValid()) return;

    quintptr ptrVal = idx.data(ReorderableStandardItemModel::DataPtrRole).value<quintptr>();
    auto *testInfo = reinterpret_cast<TEST_INFO*>(ptrVal);
    if (!testInfo) return;

    auto *testItem = new TestItem();
    testItem->setTestInfo(testInfo);
    testItem->setChecked(testInfo->checked);
    testItem->setResult(testInfo->testResult);
    // testItem->setSelected(true); //test
    // testItem->maskLower();       //test

    model->setData(idx, QSize(0, 60), Qt::SizeHintRole);
    ui->listView->setIndexWidget(idx, testItem);

    connect(testItem, &TestItem::movetoNextItem, this, &MainWindow::onMovetoNextItem);
    connect(testItem, &TestItem::checkProc, this, &MainWindow::onCheckProc);
}

void MainWindow::saveTestConfig(const QString &filePath)
{
    QJsonArray itemArray;

    // 務必依照 model 目前的列順序讀取，才能抓到拖曳後的最新順序
    for (int r = 0; r < model->rowCount(); ++r) {
        QModelIndex idx = model->index(r, 0);
        quintptr ptrVal = idx.data(ReorderableStandardItemModel::DataPtrRole).value<quintptr>();
        auto *testInfo = reinterpret_cast<TEST_INFO*>(ptrVal);
        if (!testInfo) continue;

        QJsonObject obj;
        obj["title"] = testInfo->title;       // 作為識別項目的 Key
        obj["checked"] = testInfo->checked;   // 儲存是否勾選 (Enable)
        itemArray.append(obj);
    }

    QFileInfo fileInfo(filePath);
    QDir dir = fileInfo.dir();
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            qWarning() << "無法建立目錄:" << dir.absolutePath();
        }
    }

    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(itemArray).toJson(QJsonDocument::Indented));
        file.close();
        qDebug() << "測試項目設定已儲存至:" << filePath;
    } else {
        qWarning() << "無法寫入設定檔:" << filePath;
    }
}

void MainWindow::loadTestConfig(const QString &filePath)
{
    QFile file(filePath);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return; // 第一次啟動還沒有設定檔時，維持預設順序
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    if (!doc.isArray()) return;

    QJsonArray itemArray = doc.array();
    QList<TEST_INFO*> reorderedTable;

    // 依照設定檔的順序重新排列 testTable
    for (const QJsonValue &val : std::as_const(itemArray)) {
        QJsonObject obj = val.toObject();
        QString savedTitle = obj["title"].toString();
        bool savedChecked = obj["checked"].toBool(true);

        for (int i = 0; i < testTable.size(); ++i) {
            if (testTable[i]->title == savedTitle) {
                testTable[i]->checked = savedChecked;
                reorderedTable.append(testTable.takeAt(i));
                break;
            }
        }
    }

    // 若未來程式版本新增了測試項目（不在舊設定檔內），補在最後面避免遺漏
    reorderedTable.append(testTable);
    testTable = reorderedTable;
}

QString MainWindow::getCVSFilePath(bool tempFile /*= false*/)
{
    QString qPath = QApplication::applicationDirPath()+"/" + "log";
    QDir dir(qPath);
    if(!dir.exists())
        dir.mkdir(qPath);

    qPath = QApplication::applicationDirPath()+"/" + "log/" + strMode;

    dir.setPath(qPath);
    if(!dir.exists())
        dir.mkdir(qPath);

    QString qfilePath;

    if (tempFile)
        qfilePath = qPath + "/temp.csv";
    else
    {
        for (int i=1; i<100; i++)  // 01-99
        {
            qfilePath = qPath + "/"+QDateTime::currentDateTime().toString("yyyyMMdd_")+ QString("%1").arg(i, 2, 10, QChar('0')) + ".csv";
            //qfilePath = qPath + "/"+QDateTime::currentDateTime().toString("yyyyMMdd_")+ QString::number(i) + ".csv";

            if (!QFile::exists(qfilePath))
                break;
        }
    }

    return qfilePath;
}

void MainWindow::writeCVSFile(bool result)
{
    if (qCVSPath.isEmpty())
        qCVSPath = getCVSFilePath();

    QFile file(qCVSPath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
    {
        qWarning() << "Can not write cvs file";
        return;
    }

    QTextStream out(&file);
    if (0 == file.size())
    {
        out.setGenerateByteOrderMark(true);
        out << "operator,";
        out << "SN,";
        out << "time,";
        out << "result,";
        out << "voltage,";
        out << "current,";
        // out << "4G Signal,";

        for (int i=0; i<saveTableTitle.count(); i++) {
            out << saveTableTitle[i];
            if (testTable.count() > i+1)
                out << ",";
        }
        out << "\n";
    }

    out << "202601001" << ","; // ui->operator_value->text()
    out << "A123456789012" << ","; // ui->serialno_value->text()
    out << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss") << ",";
    out << (result ? "V" : "X") << ",";
    out << saveVoltage << ",";
    out << saveCurrent << ",";
    // out << ui->signal_value->text() << ",";

    QHash<QString, const TEST_INFO*> testMap;
    testMap.reserve(testTable.size());
    for (const TEST_INFO *info : std::as_const(testTable)) {
        if (info != nullptr) {
            testMap.insert(info->title, info);
        }
    }

    for (int i = 0; i < saveTableTitle.count(); ++i) {
        const TEST_INFO *info = testMap.value(saveTableTitle[i], nullptr);

        if (info != nullptr) {
            if (info->testResult == E_PASS) {
                out << "V";
            } else if (info->testResult == E_NG) {
                out << "X";
            } else {
                out << "N/A";
            }
        } else {
            // 若 testTable 中找不到對應的 title，預設輸出 N/A
            out << "N/A";
        }

        if (i + 1 < saveTableTitle.count()) {
            out << ",";
        }
    }
    out << "\n";

    file.close();
}
