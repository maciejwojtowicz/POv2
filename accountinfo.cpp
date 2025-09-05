#include "accountinfo.h"
#include "ui_accountinfo.h"

#include "database.h"
#include "authorize.h"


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


void accountInfo::on_cancel_clicked()
{
    this -> close();
    this -> deleteLater();
    prev -> show();
    return;
}

void accountInfo::on_exportAccount_clicked()
{
    QFileDialog::getOpenFileName( this, "Wybierz plik", nullptr,  "Plik bazy danych (" + login + ".db)");
    return;
}

void accountInfo::on_deleteAccount_clicked()
{
    this -> hide();
    authorize *au = new authorize(login, this);
    au -> show();

    connect(au, &authorize::authorized, this, [this](bool verified){
        if (verified){
            dataBase dB(login);
            dB.deleteAccount();
            this -> close();
            this -> deleteLater();
            QMessageBox::information(nullptr, "Uwaga!", "Twoje konto zostało usunięte. Program się teraz wyłączy.");
    }});
    return;
}
