#include "newaccount.h"
#include "ui_newaccount.h"

#include "encrypt.h"
#include "database.h"
#include "realmainwindow.h"



newAccount::newAccount(QWidget *prevWidget, QWidget *parent)
    : QWidget(parent) , prev(prevWidget) , ui(new Ui::newAccount)
{
    ui -> setupUi(this);
    ui -> lineEdit_2 -> setEchoMode(QLineEdit::Password);
    ui -> lineEdit_3 -> setEchoMode(QLineEdit::Password);
}

newAccount::~newAccount()
{
    delete ui;
}


void newAccount::on_showPassword_clicked()
{
    passwordVisible = !passwordVisible;

    if (passwordVisible) {
        ui -> lineEdit_2 -> setEchoMode(QLineEdit::Normal);
        ui -> lineEdit_3 -> setEchoMode(QLineEdit::Normal);
        ui -> showPassword -> setText("Ukryj klucz");
        return;
    }
    else {
        ui -> lineEdit_2 -> setEchoMode(QLineEdit::Password);
        ui -> lineEdit_3 -> setEchoMode(QLineEdit::Password);
        ui -> showPassword -> setText("Pokaż klucz");
        return;
    }
    return;
}

void newAccount::on_confirm_clicked()
{
    login  = ui -> lineEdit_1 -> text();
    key    = ui -> lineEdit_2 -> text();
    repKey = ui -> lineEdit_3 -> text();

    if (login.isEmpty())                                {QMessageBox::critical(nullptr, "Błąd!", "Podaj login!");                       return;}
    if (key.isEmpty())                                  {QMessageBox::critical(nullptr, "Błąd!", "Wpisz klucz!");                       return;}
    if (key != repKey)                                  {QMessageBox::critical(nullptr, "Błąd!", "Wpisz dwa razy ten sam klucz!");      return;}

    qDebug() << "key == repkey";

    encrypt first;
    hashedPassword = first.makeKey(key).toHex();

    dataBase dB(login);
    if (!dB.create())                                   {QMessageBox::critical(nullptr, "Błąd!", "Nie udało się utworzyć bazy danych!");return;}
    if (!dB.write (empty, empty, hashedPassword, empty, empty))
                                                        {QMessageBox::critical(nullptr, "Błąd!", "Nie udało się dodać klucza!");        return;}

    this -> close();
    realMainWindow *w = new realMainWindow(login);
    w -> show();
    return;
}

void newAccount::on_cancel_clicked()
{
    this -> close();
    this -> deleteLater();
    prev -> show();
    return;
}
