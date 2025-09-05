#ifndef ACCOUNTINFO_H
#define ACCOUNTINFO_H

#include <QWidget>
#include <QString>
#include <QFileDialog>
#include <QDir>
#include <QMessageBox>

namespace Ui {
class accountInfo;
}

class accountInfo : public QWidget
{
    Q_OBJECT

public:
    explicit accountInfo(QString &l, QWidget *prevWidget = nullptr, QWidget *parent = nullptr);
    ~accountInfo();

private slots:
    void on_cancel_clicked();
    void on_exportAccount_clicked();
    void on_deleteAccount_clicked();

private:
    Ui::accountInfo *ui;
    QWidget *prev;

    bool ver = false;
    int keyID = 1;

    QString login;
    QString date = "Data_utworzenia";
    QString hour = "Godzina";

};

#endif // ACCOUNTINFO_H
