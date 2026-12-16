#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    void startTestGo();
    void stopTestGo();
    void editItems(bool enable);
    void checkAllResult();
    void testResult(bool result);

private slots:
    void movetoNextItem(int index);
    void on_listWidget_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);
    void on_checkAll_clicked(bool checked);
    void processPartialChcek();

private:
    Ui::MainWindow *ui;
    bool m_isInternalCodeChange = false;
};
#endif // MAINWINDOW_H
