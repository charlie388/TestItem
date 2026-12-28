#include "testitem.h"
#include "ui_testitem.h"

TestItem::TestItem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TestItem)
{
    ui->setupUi(this);
    connect(ui->checkBox, &QCheckBox::clicked, this, &TestItem::onCheckBoxClicked);
    connect(ui->pass_Button, &QPushButton::clicked, this, &TestItem::onPass_ButtonClicked);
    connect(ui->ng_Button, &QPushButton::clicked, this, &TestItem::onNg_ButtonClicked);
}

TestItem::~TestItem()
{
    delete ui;
}

void TestItem::setCheckBoxEnabled(bool enable)
{
    m_info->checkBoxEnabled = enable;
    ui->checkBox->setEnabled(enable);

    if(enable) { ui->mask_Label->raise(); }
    else { ui->mask_Label->lower(); }
}

bool TestItem::isChecked()
{
    return ui->checkBox->isChecked();
}

void TestItem::setChecked(bool bCheck)
{
    m_info->checked = bCheck;
    ui->checkBox->setChecked(bCheck);
}

void TestItem::setTestInfo(TEST_INFO *info)
{
    m_info = info;
    ui->title->setText(m_info->title);

    if (m_info->testWay == E_AUTO) {
        ui->pass_Button->setEnabled(false);
        ui->pass_Button->hide();
    }
    else if (m_info->testWay == E_MANUAL) {
        ui->judge->hide();
    }
}

void TestItem::setSelected(bool select)
{
    if(m_info->testWay == E_AUTO) {
        ui->judge->setEnabled(select);
    }
    else if (m_info->testWay == E_MANUAL) {
        ui->pass_Button->setEnabled(select);
    }

    ui->ng_Button->setEnabled(select);
}

void TestItem::setResult(TEST_RESULT result)
{
    if (ui->checkBox->isChecked())
    {
        if (result == E_NG) {
            ui->result->setText(tr("NG"));
            ui->result->setStyleSheet("QLabel {color: red; background-color: transparent; } ");
        } else if(result == E_PASS) {
            ui->result->setText(tr("PASS"));
            ui->result->setStyleSheet("QLabel {color: green; background-color: transparent; } ");
        } else {
            ui->result->setText(tr(""));
            ui->result->setStyleSheet("");
        }
    }

    m_info->testResult = result;
    emit movetoNextItem(result);
}

void TestItem::clearResult()
{
    m_info->testResult = E_NONE;
    ui->result->setText("");
}

TEST_RESULT TestItem::getResult()
{
    return m_info->testResult;
}

void TestItem::onNg_ButtonClicked()
{
    setResult(E_NG);
}

void TestItem::onPass_ButtonClicked()
{
    setResult(E_PASS);
}

void TestItem::onCheckBoxClicked(bool checked)
{
    m_info->checked = checked;
    emit checkProc(checked);
}
