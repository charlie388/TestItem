#ifndef INPUTDEVICEIDDIALOG_H
#define INPUTDEVICEIDDIALOG_H

#include <QDialog>

namespace Ui {
class InputDeviceIDDialog;
}

class InputDeviceIDDialog : public QDialog
{
    Q_OBJECT

public:
    explicit InputDeviceIDDialog(QWidget *parent = nullptr);
    ~InputDeviceIDDialog();

    QString deviceID();

private slots:
    void onEnter_pushButtonClicked();

    void onDeviceid_lineEditTextEdited(const QString &arg1);

private:
    Ui::InputDeviceIDDialog *ui;
};

#endif // INPUTDEVICEIDDIALOG_H
