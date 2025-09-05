#include "authorize.h"
#include "ui_authorize.h"

#include "database.h"
#include "encrypt.h"


authorize::authorize(QString &l, QWidget *prevWidget, QWidget *parent)
    : QWidget(parent) ,  prev(prevWidget) , ui(new Ui::authorize)
{
    ui -> setupUi(this);
    ui -> lineEdit -> setEchoMode(QLineEdit::Password);
    path = l;
}

authorize::~authorize()
{
    delete ui;
}


void authorize::on_showPassword_clicked()
{
    passwordVisible = !passwordVisible;

    if (passwordVisible)
    {
        ui -> lineEdit -> setEchoMode(QLineEdit::Normal);
        ui -> showPassword -> setText("Ukryj klucz");
        return;
    } else
    {
        ui -> lineEdit -> setEchoMode(QLineEdit::Password);
        ui -> showPassword -> setText("Pokaż klucz");
        return;
    }
    return;
}

void authorize::on_confirm_clicked()
{
    encrypt e;
    dataBase dB(path);

    QString cinPassword = ui -> lineEdit -> text();
    QString hashedPassword = e.makeKey(cinPassword).toHex();
    QString dbKey = dB.searchPassword(keyID);

    if (cinPassword.isEmpty())   {QMessageBox::critical(nullptr, "Błąd!", "Wpisz klucz!");           return;}
    if (dbKey != hashedPassword) {QMessageBox::critical(nullptr, "Błąd!", "Niepoprawny klucz!");     return;}

    emit authorized(true);
    this -> close();
    this -> deleteLater();
    return;
}

void authorize::on_cancel_clicked()
{
    this -> close();
    this -> deleteLater();
    prev -> show();
    return;
}
