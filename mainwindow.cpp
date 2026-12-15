#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "testitem.h"
#include<QThread>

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
        { E_MANUAL,  tr("test item 01"), &testItem01Form},
        { E_AUTO,    tr("test item 02"), &testItem02Form},
        { E_MANUAL,  tr("test item 03"), &testItem03Form},
        { E_AUTO,    tr("test item 04"), &testItem04Form},
    };

    for (int i = 0; i < sizeof(testTable)/sizeof (TEST_INFO); i++) {
        TestItem *pItem =  new TestItem(this);
        pItem->setTestInfo(testTable[i]);
        pItem->setChecked(true);

        QListWidgetItem *item = new QListWidgetItem;
        item->setSizeHint(pItem->size());

        ui->listWidget->addItem(item);
        ui->listWidget->setItemWidget(item, pItem);
        pItem ->setIndex(ui->listWidget->row(item));

        ui->stackedWidget->addWidget(testTable[i].pTestForm);

        connect(pItem, &TestItem::movetoNextItem, this, &MainWindow::movetoNextItem);
        connect(pItem, &TestItem::reviewItem, this, &MainWindow::reviewItem);
        connect(pItem, &TestItem::processPartialChcek, this, &MainWindow::processPartialChcek);

        connect(pItem->m_info.pTestForm,  &TestForm::ng, this, &MainWindow::ng);
        connect(pItem->m_info.pTestForm,  &TestForm::pass, this, &MainWindow::pass);

    }
    processPartialChcek();
    editItems(true);

    //block signal to slot on ui->listWidget
    QSignalBlocker blocker(ui->listWidget);
    ui->listWidget->clearSelection();  // 移除當前的itme focus 多選
    ui->listWidget->setCurrentRow(-1); // 移除當前的itme focus 單選
    ui->listWidget->setCurrentIndex(QModelIndex()); // 徹底清空內部 Index 焦點

    ui->stackedWidget->setCurrentIndex(0); // it point blank widget;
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
        TestItem* testItem = qobject_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if (testItem && testItem->isChecked()) {
            testItem->setSelected(true);
            ui->stackedWidget->setCurrentWidget(testItem->m_info.pTestForm);
            testItem->m_info.pTestForm->startTest();
            ui->listWidget->setCurrentRow(i);
            qDebug() << "startTest " << testItem->m_info.title;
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
        TestItem* testItem = qobject_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if (testItem && testItem->isChecked() && (testItem->getResult()==E_NONE)) {
            testItem->setSelected(false);
            testItem->m_info.pTestForm->prepareClose();
            QEventLoop loop;
            connect(testItem->m_info.pTestForm, &TestForm::readyToBeDeleted, &loop, &QEventLoop::quit);
            loop.exec();
            qDebug() << "stopTest " << testItem->m_info.title;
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

void MainWindow::setTestItemResult(bool result, int sleepTime /*= 0*/)
{
    TestItem* pCurrentItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->currentItem()));

    if (sleepTime)
    {
        repaint();
        QThread::msleep(sleepTime);
    }
    //else
    //    QThread::msleep(100);

    if (pCurrentItem)
    {
        if (result)
            pCurrentItem->setResult(E_PASS);
        else
            pCurrentItem->setResult(E_NG);
    }
}

void MainWindow::movetoNextItem(int index)
{
    // qDebug() << "MainWindow::movetoNextItem";

    TestItem* previousItem = qobject_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(index)));
    previousItem->setSelected(false);
    previousItem->m_info.pTestForm->prepareClose();
    QEventLoop loop;
    connect(previousItem->m_info.pTestForm, &TestForm::readyToBeDeleted, &loop, &QEventLoop::quit);
    loop.exec();
    qDebug() << "pPreviousItem " << previousItem->m_info.title;

    int count = ui->listWidget->count();
    int i;
    for (i=index+1; i<count; i++) {
        TestItem* testItem = qobject_cast<TestItem*>(ui->listWidget->itemWidget(ui->listWidget->item(i)));

        if (testItem && testItem->isChecked()) {
            testItem->setSelected(true);
            ui->stackedWidget->setCurrentWidget(testItem->m_info.pTestForm);
            testItem->m_info.pTestForm->startTest();
            ui->listWidget->setCurrentRow(i);
            qDebug() << "pCurrentItem " << testItem->m_info.title;
            break;
        }
    }

    if(i>=count) {
        checkAllResult();
        stopTestGo();
    }
}

void MainWindow::reviewItem(int index)
{
    ui->listWidget->setCurrentRow(index);
}

void MainWindow::on_listWidget_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous)
{
    qDebug() << "MainWindow::on_listWidget_currentItemChanged";
    TestItem* previousItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(previous));
    if (previousItem) {
        previousItem->maskRaise();
    }

    TestItem* currentItem = dynamic_cast<TestItem*>(ui->listWidget->itemWidget(current));
    if (currentItem) {
        currentItem->maskLower();
        ui->stackedWidget->setCurrentWidget(currentItem->m_info.pTestForm);
    }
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

void MainWindow::ng()
{
    setTestItemResult(false, 100);
}

void MainWindow::pass()
{
    setTestItemResult(true, 100);
}