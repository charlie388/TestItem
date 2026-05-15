#include "testitem.h"
#include "ui_testitem.h"

TestItem::TestItem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TestItem)
{
    ui->setupUi(this);
    reviewable = false;
}

TestItem::~TestItem()
{
    delete ui;
}

void TestItem::setCheckBoxEnabled(bool enable)
{
    ui->checkBox->setEnabled(enable);
}

bool TestItem::isChecked()
{
    return ui->checkBox->isChecked();
}

void TestItem::setChecked(bool bCheck)
{
    ui->checkBox->setChecked(bCheck);
}

void TestItem::setTestInfo(TEST_INFO &info)
{
    m_info = info;
    ui->title->setText(m_info.title);

    if (m_info.testWay == E_AUTO) {
        ui->pass_Button->setEnabled(false);
        ui->pass_Button->hide();
    }
    else if (m_info.testWay == E_MANUAL) {
        ui->judge->hide();
    }
}

void TestItem::setSelected(bool select)
{
    if(m_info.testWay == E_AUTO) {
        ui->judge->setEnabled(select);
    }
    else if (m_info.testWay == E_MANUAL) {
        ui->pass_Button->setEnabled(select);
    }

    ui->ng_Button->setEnabled(select);
}

void TestItem::setResult(TEST_RESULT result)
{
    m_result = result;

    if (ui->checkBox->isChecked())
    {
        if (E_NG == result)
        {
            ui->result->setText(tr("NG"));
            ui->result->setStyleSheet("QLabel {color: red; background-color: transparent; } ");
        }
        else
        {
            ui->result->setText(tr("PASS"));
            ui->result->setStyleSheet("QLabel {color: green; background-color: transparent; } ");
        }
    }

    emit movetoNextItem(this->index);
}

void TestItem::clearResult()
{
    m_result = E_NONE;
    ui->result->setText("");
}

TEST_RESULT TestItem::getResult()
{
    return m_result;
}

void TestItem::setIndex(int index)
{
    this->index = index;
}

int TestItem::getIndex()
{
    return this->index;
}

void TestItem::maskRaise()
{
    ui->mask_Button->raise();
}

void TestItem::maskLower()
{
    ui->mask_Button->lower();
}

void TestItem::on_ng_Button_clicked()
{
    setResult(E_NG);
}

void TestItem::on_pass_Button_clicked()
{
    setResult(E_PASS);
}

void TestItem::on_mask_Button_clicked()
{
    if(reviewable) {
        emit reviewItem(index);
    }
}

void TestItem::on_checkBox_clicked(bool checked)
{
    emit processPartialChcek();
}

