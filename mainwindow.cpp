#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QFile>
#include <QDir>
#include <QSettings>
#include "testitem.h"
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
    strMode = "demo";

/**************************** Test Item Setting Start ***********************************************/

    // 若是testForm有emit setResult(E_PASS) or setResult(E_NG)，就是E_AUTO。反之則為E_MANUAL
    testTable =
        {
            { E_MANUAL, tr("item01"), tr("test item 01"), [](QWidget *parent) -> TestForm* { return new TestForm01(parent); }},
            { E_AUTO,   tr("item02"), tr("test item 02"), [](QWidget *parent) -> TestForm* { return new TestForm02(parent); }},
            { E_MANUAL, tr("item03"), tr("test item 03"), [](QWidget *parent) -> TestForm* { return new TestForm03(parent); }},
            { E_AUTO,   tr("item04"), tr("test item 04"), [](QWidget *parent) -> TestForm* { return new TestForm04(parent); }},
        };

    QString cfgPath = QApplication::applicationDirPath();
    cfgPath += "/cfg/testitem.ini";

    if (!QFile::exists(cfgPath))
        creatTestItemDefCfg(cfgPath, testTable);

    QSettings settings(cfgPath, QSettings::IniFormat);
    settings.beginGroup("item");
    for (int i = 0; i < testTable.size(); i++) {

        //check iniKey only contain alphabetic and number.
        QString iniKey = testTable[i].iniKey;
        static const QRegularExpression re("[^a-zA-Z0-9]");
        iniKey.remove(re);
        testTable[i].iniKey = iniKey;

        TestItem *pItem =  new TestItem(this);
        pItem->setTestInfo(testTable[i]);

        if (settings.value(pItem->m_info.iniKey).toInt()) {
            pItem->setChecked(true);
        } else {
            pItem->setChecked(false);
        }

        QListWidgetItem *item = new QListWidgetItem;
        item->setSizeHint(pItem->size());

        ui->listWidget->addItem(item);
        ui->listWidget->setItemWidget(item, pItem);

        connect(pItem, &TestItem::movetoNextItem, this, &MainWindow::movetoNextItem);
        connect(pItem, &TestItem::processPartialChcek, this, &MainWindow::processPartialChcek);
    }
    settings.endGroup();

    processPartialChcek();
    editItems(true);

    ui->listWidget->setCurrentRow(-1);  // 移除當前的itme focus
    ui->listWidget->viewport()->installEventFilter(this);
/**************************** Test Item Setting End   ***********************************************/
    saveCurrent = QString("");  // device current
    saveVoltage = QString("");  // device voltage
}

MainWindow::~MainWindow()
{
    saveTestItemCfg();
    delete ui;
}

void MainWindow::startTestGo()
{
    editItems(false);

    ui->result_value->setText("");
    int i = 0;
    int count = ui->listWidget->count();

    for (i=0; i<count; i++)
    {
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if (testItem) { testItem->clearResult(); }
    }

    // in cass reenter startTestGo() before finish
    if (currentTestForm != nullptr) {
        int index = ui->listWidget->currentRow();
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(index)));
        testItem->setSelected(false);
        testItem->maskRaise();

        if (currentTestForm != nullptr) {
            // currentTestForm->disconnect();
            ui->vContainerLayout->removeWidget(currentTestForm);
            currentTestForm->deleteLater();
            currentTestForm = nullptr;
        }
    }

    for(i=0; i<count; i++) {
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if (testItem && testItem->isChecked()) {
            testItem->setSelected(true);
            testItem->maskLower();
            qDebug() << "startTestGo " << testItem->m_info.title;
            ui->listWidget->setCurrentRow(i);

            currentTestForm = testTable[i].formFactory(this);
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
    int count = ui->listWidget->count();
    for(int i=0; i<count; i++) {
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if (testItem && testItem->isChecked() && (testItem->getResult()==E_NONE)) {
            testItem->setSelected(false);
            testItem->maskRaise();
            qDebug() << "stopTestGo " << testItem->m_info.title;

            if (currentTestForm != nullptr) {
                QEventLoop loop;
                connect(currentTestForm, &TestForm::readyToBeDeleted, &loop, &QEventLoop::quit);
                currentTestForm->prepareClose();
                loop.exec();
            }
            break;
        }
    }

    ui->listWidget->setCurrentRow(-1);  // 移除當前的itme focus
    if (currentTestForm != nullptr) {
        // currentTestForm->disconnect();
        ui->vContainerLayout->removeWidget(currentTestForm);
        currentTestForm->deleteLater();
        currentTestForm = nullptr;
    }

    editItems(true);
}

void MainWindow::editItems(bool enable)
{
    int count = ui->listWidget->count();
    for(int i=0; i<count; i++) {
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if (testItem) { testItem->setCheckBoxEnabled(enable); }
    }
    ui->checkAll->setEnabled(enable);
}

void MainWindow::checkAllResult()
{
    for (int i=0; i<ui->listWidget->count(); i++)
    {
        TestItem* pCurrentItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if (pCurrentItem)
        {
            if (pCurrentItem->isChecked() &&
                E_PASS != pCurrentItem->getResult())
            {
                ui->result_value->setStyleSheet("QLabel { background:snow; color:red; border-width: 2px; border-style: solid; border-color:LightGray;}");
                ui->result_value->setText("NG");
                testResult(false);
                return;
            }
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
}

// protected:

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->listWidget->viewport()) {
        switch (event->type()) {
        // case QEvent::Wheel:               // 攔截滾輪
        case QEvent::MouseButtonPress:    // 攔截滑鼠按下（防止設定 currentItem）
        case QEvent::MouseButtonDblClick: // 攔截滑鼠雙擊
        case QEvent::MouseMove:           // 攔截滑鼠按住拖曳（防止切換 currentItem）
            return true; // 直接吃掉事件，不讓 QListWidget 處理
        default:
            break;
        }
    }
    return QWidget::eventFilter(obj, event);
}

//private slots:

void MainWindow::movetoNextItem()
{
    int index = ui->listWidget->currentRow();
    TestItem* previousItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(index)));
    previousItem->setSelected(false);
    previousItem->maskRaise();
    qDebug() << "pPreviousItem " << previousItem->m_info.title;

    if (currentTestForm != nullptr) {
        // 使用 Qt::SingleShotConnection (Qt 6+) 確保只觸發一次，並避免阻塞主執行緒
        connect(currentTestForm, &TestForm::readyToBeDeleted, this, [this, index]() {

            int count = ui->listWidget->count();
            int i;
            for (i=index+1; i<count; i++) {
                TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

                if (testItem && testItem->isChecked()) {
                    testItem->setSelected(true);
                    testItem->maskLower();
                    qDebug() << "pCurrentItem " << testItem->m_info.title;
                    ui->listWidget->setCurrentRow(i);

                    if (currentTestForm != nullptr) {
                        // currentTestForm->disconnect();
                        ui->vContainerLayout->removeWidget(currentTestForm);
                        currentTestForm->deleteLater();
                        currentTestForm = nullptr;
                    }

                    currentTestForm = testTable[i].formFactory(this);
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

void MainWindow::onCheckAllClicked(bool checked)
{
    Qt::CheckState state = Qt::Checked;
    if(checked) {
        state = Qt::Checked;
    } else {
        state = Qt::Unchecked;
    }

    for (int i=0; i< ui->listWidget->count(); i++)
    {
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));
        if (testItem) { testItem->setChecked(state); }
    }

    ui->checkAll->setCheckState(state);
}

void MainWindow::processPartialChcek()
{
    TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(0)));
    bool checkState = testItem->isChecked();
    int i = 0;
    for (i=0; i< ui->listWidget->count(); i++) {
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));
        if(checkState != testItem->isChecked()) {
            ui->checkAll->setCheckState(Qt::PartiallyChecked);
            break;
        }
    }
    if(i == ui->listWidget->count()) {
        if(checkState == true) {
            ui->checkAll->setCheckState(Qt::Checked);
        } else {
            ui->checkAll->setCheckState(Qt::Unchecked);
        }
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

void MainWindow::creatTestItemDefCfg(const QString& path, const std::vector<TEST_INFO>& infoList)
{
    QSettings settings(path,QSettings::IniFormat);

    settings.beginGroup("item");
    for (const auto& info : infoList) {
        settings.setValue(info.iniKey, 1);
    }
    settings.endGroup();
}

void MainWindow::saveTestItemCfg()
{
    QString cfgPath = QApplication::applicationDirPath();
    cfgPath += "/cfg/testitem.ini";

    QSettings settings(cfgPath, QSettings::IniFormat);

    settings.beginGroup("item");
    for (int i=0; i<ui->listWidget->count(); i++)
    {
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));
        if (testItem) {
            settings.setValue(testItem->m_info.iniKey, (int)testItem->isChecked());
        }
    }
    settings.endGroup();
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
        showErrorMessageBox(tr("Can not write cvs file"));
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

        for (int i=0; i<ui->listWidget->count(); i++)
        {
            TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));
            out << testItem->m_info.title;
            if (ui->listWidget->count() > i+1)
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

    for (int i=0; i<ui->listWidget->count(); i++)
    {
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if(testItem->getResult() == E_PASS) {
            out << "V";
        } else if(testItem->getResult() == E_NG) {
            out << "X";
        } else {
            out << "N/A";
        }
        if (ui->listWidget->count() > i+1)
            out << ",";
    }
    out << "\n";

    file.close();
}
