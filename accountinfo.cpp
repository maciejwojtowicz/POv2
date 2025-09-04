#include "accountinfo.h"
#include "ui_accountinfo.h"

#include "database.h"
#include "authorize.h"

#include <QFileDialog>
#include <QDir>


accountInfo::accountInfo(QString &l, QWidget *prevWidget, QWidget *parent)
    : QWidget(parent), prev(prevWidget), ui(new Ui::accountInfo)
{
    ui->setupUi(this);
    login = l;
    dataBase dB(l);
    dB.open();
    ui -> date -> setText(dB.search(keyID, date));
    ui -> hour -> setText(dB.search(keyID, hour));
}

accountInfo::~accountInfo()
{
    delete ui;
}


void accountInfo::on_pushButton_4_clicked()
{
    this -> hide();
    prev -> show();
}

void accountInfo::on_pushButton_2_clicked()
{
    QString fileName = QFileDialog::getOpenFileName( this, "Wybierz plik", nullptr,  "Plik bazy danych (" + login + ".db)");
}

void accountInfo::on_pushButton_3_clicked()
{
    authorize *w = new authorize(login);
    this -> close();
    w -> show();
}
