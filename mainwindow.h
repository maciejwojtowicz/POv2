#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QMessageBox>
#include <QFile>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_newAccount_clicked();
    void on_showPassword_clicked();
    void on_confirm_clicked();

private:
    int keyId = 1;


    QString cinLogin;
    QString cinPassword;
    QString path;

    QString hashedCinPassword;
    QString dbKey;

    bool passwordVisible = false;
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
