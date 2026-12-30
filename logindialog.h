#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();

    void setMode(QString str);
    void setUserID(QString str);
    void setComport(QString str);
    void setFwInfo(QString str);
    void setPartNumber(QString str);

    QString getMode();
    QString getUserID();
    QString getComport();
    QString getFwInfo();
    QString getPartNumber();

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void onEnter_pushButtonClicked();
    void onFw_info_sel_pushButtonClicked();

private:
    Ui::LoginDialog *ui;
    QString partNumber;
};

#endif // LOGINDIALOG_H
