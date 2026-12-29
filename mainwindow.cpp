#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTimer>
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
    connect(ui->pbStopTest, &QPushButton::clicked, this, [this](){
        stopTestGo();
    });
    connect(ui->pbStartTest, &QPushButton::clicked, this, [this](){
        startTestGo();
    });
    connect(ui->checkAll, &QCheckBox::clicked, this, &MainWindow::onCheckAllClicked);
    connect(ui->actionTestItemCook, &QAction::triggered, this, &MainWindow::onActionTestItemCookTriggered);
    strMode = "demo";

    /**************************** Test Item Setting Start ***********************************************/
    model = new ReorderableStandardItemModel(ui->listView);
    ui->listView->setModel(model);

    // 若是testForm有emit setResult(E_PASS) or setResult(E_NG)，就是E_AUTO。反之則為E_MANUAL
    // title 每項要唯一，不然存檔會亂掉
    testTable = {
        new TEST_INFO{false, true, "TestItem01", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem02", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        new TEST_INFO{false, true, "TestItem03", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem04", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        new TEST_INFO{false, true, "TestItem05", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem06", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        new TEST_INFO{false, true, "TestItem07", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem08", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        new TEST_INFO{false, true, "TestItem09", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem10", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        new TEST_INFO{false, true, "TestItem11", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem12", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        new TEST_INFO{false, true, "TestItem13", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem14", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        new TEST_INFO{false, true, "TestItem15", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem16", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        new TEST_INFO{false, true, "TestItem17", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem18", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        new TEST_INFO{false, true, "TestItem19", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
        new TEST_INFO{false, true, "TestItem20", E_AUTO,   E_NONE, [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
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
    saveCurrent = QString("");  // device current
    saveVoltage = QString("");  // device voltage

    infoForm.setNotice("Test is Ready");
    ui->vContainerLayout->addWidget(&infoForm);
    infoForm.show();
}

MainWindow::~MainWindow()
{
    qDeleteAll(testTable);
    testTable.clear();
    delete ui;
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

    // startTest();
    stopTestGo();
}

//private slots:

void MainWindow::onActionTestItemCookTriggered(bool checked)
{
    m_isCookMode = checked;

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
    int currentRow = -1;
    for (int r = 0; r < model->rowCount(); ++r) {
        if (ui->listView->indexWidget(model->index(r, 0)) == sender()) {
            currentRow = r;
            break;
        }
    }
    QModelIndex idx = model->index(currentRow, 0);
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
                stopTestGo();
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

//private:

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
