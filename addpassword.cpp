#include "addpassword.h"
#include "ui_addpassword.h"

#include "database.h"
#include "encrypt.h"
#include "realmainwindow.h"

#include <QMessageBox>

addPassword::addPassword(QString &l, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::addPassword)
{
    ui -> setupUi(this);

    path = l;
}

addPassword::~addPassword()
{
    delete ui;
}


void addPassword::on_pushButton_clicked()
{
    name        = ui -> lineEdit_5 -> text();
    login       = ui -> lineEdit   -> text();
    password    = ui -> lineEdit_2 -> text();
    repPassword = ui -> lineEdit_3 -> text();
    URL         = ui -> lineEdit_4 -> text();

    if (login.isEmpty())        {QMessageBox::critical(nullptr, "Błąd!", "Podaj login!");                     return;}
    if (password.isEmpty())     {QMessageBox::critical(nullptr, "Błąd!", "Podaj hasło!");                     return;}
    if (password != repPassword){QMessageBox::critical(nullptr, "Błąd!", "Nieprawidłowe powtórzenie hasła!"); return;}

    dataBase dB(path);
    encrypt e;
    key = dB.searchPassword(keyId);
    xorPassword = e.xorEncrypt(password, key);
    dB.write(name, login, password, URL);

    this -> close();
    realMainWindow *w = new realMainWindow(path);
    w -> show();
    return;



}
