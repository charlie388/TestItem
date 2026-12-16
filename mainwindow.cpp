#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "testitem.h"
#include<QThread>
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

    TEST_INFO testTable[] =
    {
        { E_MANUAL,  tr("test item 01"), new TestForm01(this)},
        { E_AUTO,    tr("test item 02"), new TestForm02(this)},
        { E_MANUAL,  tr("test item 03"), new TestForm03(this)},
        { E_AUTO,    tr("test item 04"), new TestForm04(this)},
    };

    for (int i = 0; i < sizeof(testTable)/sizeof (TEST_INFO); i++) {
        TestItem *pItem =  new TestItem(this);
        pItem->setTestInfo(testTable[i]);
        pItem->setChecked(true);

        QListWidgetItem *item = new QListWidgetItem;
        item->setSizeHint(pItem->size());

        ui->listWidget->addItem(item);
        ui->listWidget->setItemWidget(item, pItem);

        ui->stackedWidget->addWidget(testTable[i].pTestForm);

        connect(pItem, &TestItem::movetoNextItem, this, &MainWindow::movetoNextItem);
        connect(pItem, &TestItem::processPartialChcek, this, &MainWindow::processPartialChcek);

        connect(pItem->m_info.pTestForm,  &TestForm::setResult, pItem, &TestItem::setResult);
    }
    processPartialChcek();
    editItems(true);

    ui->listWidget->setCurrentRow(-1);  // 移除當前的itme focus
    ui->stackedWidget->setCurrentIndex(0); // it point blank widget

    ui->listWidget->viewport()->installEventFilter(this);
}

MainWindow::~MainWindow()
{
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


    for(i=0; i<count; i++) {
        TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if (testItem && testItem->isChecked()) {
            testItem->setSelected(true);
            testItem->maskLower();
            qDebug() << "startTestGo " << testItem->m_info.title;
            ui->stackedWidget->setCurrentWidget(testItem->m_info.pTestForm);
            ui->listWidget->setCurrentRow(i);
            testItem->m_info.pTestForm->startTest();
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
            QEventLoop loop;
            connect(testItem->m_info.pTestForm, &TestForm::readyToBeDeleted, &loop, &QEventLoop::quit);
            testItem->m_info.pTestForm->prepareClose();
            loop.exec();
            break;
        }
    }

    ui->listWidget->setCurrentRow(-1);  // 移除當前的itme focus
    ui->stackedWidget->setCurrentIndex(0); // it point blank widget;

    editItems(true);
}

void MainWindow::editItems(bool enable)
{
    int count = ui->listWidget->count();
    for(int i=0; i<count; i++) {
        TestItem* testItem = qobject_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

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

    // 使用 Qt::SingleShotConnection (Qt 6+) 確保只觸發一次，並避免阻塞主執行緒
    connect(previousItem->m_info.pTestForm, &TestForm::readyToBeDeleted, this, [this, index]() {

        int count = ui->listWidget->count();
        int i;
        for (i=index+1; i<count; i++) {
            TestItem* testItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

            if (testItem && testItem->isChecked()) {
                testItem->setSelected(true);
                testItem->maskLower();
                qDebug() << "pCurrentItem " << testItem->m_info.title;
                ui->stackedWidget->setCurrentWidget(testItem->m_info.pTestForm);
                ui->listWidget->setCurrentRow(i);
                testItem->m_info.pTestForm->startTest();
                break;
            }
        }

        if(i>=count) {
            stopTestGo();
            checkAllResult();
        }

    }, Qt::SingleShotConnection);
    previousItem->m_info.pTestForm->prepareClose();
}

void MainWindow::on_checkAll_clicked(bool checked)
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
