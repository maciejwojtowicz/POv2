#ifndef REALMAINWINDOW_H
#define REALMAINWINDOW_H

#include <QWidget>
#include <QString>
#include <QSqlTableModel>
#include <QTableView>
#include <QSqlError>
#include <QDebug>
#include <QClipboard>
#include <QDateTime>

namespace Ui {
class realMainWindow;
}

class realMainWindow : public QWidget
{
    Q_OBJECT


public:
    explicit realMainWindow(QString &l, QWidget *parent = nullptr);
    ~realMainWindow();

private slots:
    void on_addPassword_clicked();
    void on_refresh_clicked();
    void on_copyPassword_clicked();
    void on_aboutAcc_clicked();
    void on_showInfo_clicked();
    void on_deletePassword_clicked();

private:
    Ui::realMainWindow *ui;

    int  keyID = 1;
    int  id;
    void loadModel();
    void searchid();

    QString login;
};

#endif // REALMAINWINDOW_H
