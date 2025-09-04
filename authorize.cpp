#include "authorize.h"
#include "ui_authorize.h"

#include "database.h"
#include "encrypt.h"

#include <QMessageBox>

authorize::authorize(QString &l, QWidget *parent)
    : QWidget(parent), ui(new Ui::authorize)
{
    ui -> setupUi(this);
    ui -> lineEdit -> setEchoMode(QLineEdit::Password);
    path = l;
}

authorize::~authorize()
{
    delete ui;
}


void authorize::on_pushButton_clicked()
{
    passwordVisible = !passwordVisible;

    if (passwordVisible)
    {
        ui -> lineEdit -> setEchoMode(QLineEdit::Normal);
        ui -> pushButton -> setText("Ukryj klucz");
        return;
    } else
    {
        ui -> lineEdit -> setEchoMode(QLineEdit::Password);
        ui -> pushButton -> setText("Pokaż klucz");
        return;
    }
}

bool authorize::on_pushButton_2_clicked()
{
    encrypt e;
    dataBase dB(path);

    QString cinPassword = ui -> lineEdit -> text();
    QString hashedPassword = e.makeKey(cinPassword).toHex();
    QString dbKey = dB.searchPassword(keyID);

    if (cinPassword.isEmpty())   {QMessageBox::critical(nullptr, "Błąd!", "Wpisz klucz!");           return false;}
    if (dbKey != hashedPassword) {QMessageBox::critical(nullptr, "Błąd!", "Niepoprawny klucz!");     return false;}

    dB.deleteAccount();

    QMessageBox::information(nullptr, "Uwaga!", "Twoje konto zostało usunięte. Program się teraz wyłączy.");
    this -> close();
    return true;
}

