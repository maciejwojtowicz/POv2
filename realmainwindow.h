#ifndef REALMAINWINDOW_H
#define REALMAINWINDOW_H

#include <QWidget>
#include <QString>
#include <QSqlTableModel>
#include <QTableView>
#include <QSqlError>
#include <QDebug>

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
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_6_clicked();

private:
    Ui::realMainWindow *ui;

    void searchid();
    int keyID = 1;
    int id;

    QString login;

};

#endif // REALMAINWINDOW_H
