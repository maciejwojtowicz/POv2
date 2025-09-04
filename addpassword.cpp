#include "addpassword.h"
#include "ui_addpassword.h"

#include "database.h"
#include "encrypt.h"
#include "realmainwindow.h"

#include <QMessageBox>


addPassword::addPassword(QString &l, QWidget *prevWidget, QWidget *parent)
    : QWidget(parent) , prev(prevWidget) , ui(new Ui::addPassword)
{
    ui -> setupUi(this);
    ui -> lineEdit_2 -> setEchoMode(QLineEdit::Password);
    ui -> lineEdit_3 -> setEchoMode(QLineEdit::Password);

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
    addInfo     = ui -> lineEdit_6 -> toPlainText();


    if (login.isEmpty())        {QMessageBox::critical(nullptr, "Błąd!", "Podaj login!");                     return;}
    if (password.isEmpty())     {QMessageBox::critical(nullptr, "Błąd!", "Podaj hasło!");                     return;}
    if (password != repPassword){QMessageBox::critical(nullptr, "Błąd!", "Nieprawidłowe powtórzenie hasła!"); return;}

    dataBase dB(path);
    key = dB.searchPassword(keyId);

    encrypt e;
    QByteArray xorPassword = e.xorEncrypt(password.toUtf8(), key.toUtf8());

    dB.write(name, login, xorPassword, URL, addInfo);

    qDebug() << "dodano haslo: " << xorPassword;

    this -> close();
    realMainWindow *w = new realMainWindow(path);
    w -> show();
    return;
}

void addPassword::on_pushButton_2_clicked()
{
    passwordVisible = !passwordVisible;

    if (passwordVisible) {
        ui -> lineEdit_2 -> setEchoMode(QLineEdit::Normal);
        ui -> lineEdit_3 -> setEchoMode(QLineEdit::Normal);
        ui -> pushButton_2 -> setText("Ukryj hasło");
        return;
    }
    else {
        ui -> lineEdit_2 -> setEchoMode(QLineEdit::Password);
        ui -> lineEdit_3 -> setEchoMode(QLineEdit::Password);
        ui -> pushButton_2 -> setText("Pokaż hasło");
        return;
    }
}

void addPassword::on_pushButton_3_clicked()
{
    this -> hide();
    prev -> show();
}
