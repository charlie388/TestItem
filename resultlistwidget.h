#ifndef RESULTLISTWIDGET_H
#define RESULTLISTWIDGET_H

#include <QWidget>

namespace Ui {
class ResultListWidget;
}

class ResultListWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ResultListWidget(QWidget *parent = nullptr);
    ~ResultListWidget();

    void addResultItem(QString time, QString deviceID, bool result);

private:
    Ui::ResultListWidget *ui;
};

#endif // RESULTLISTWIDGET_H
