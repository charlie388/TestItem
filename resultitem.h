#ifndef RESULTITEM_H
#define RESULTITEM_H

#include <QWidget>

namespace Ui {
class ResultItem;
}

class ResultItem : public QWidget
{
    Q_OBJECT

public:
    explicit ResultItem(QWidget *parent = nullptr);
    ~ResultItem();

    void setResultItem(QString time, QString deviceID, bool result);

private:
    Ui::ResultItem *ui;
};

#endif // RESULTITEM_H
