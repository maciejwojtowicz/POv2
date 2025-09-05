#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "database.h"
#include "newaccount.h"
#include "encrypt.h"
#include "realmainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui -> setupUi(this);
    ui -> lineEdit_2 -> setEchoMode(QLineEdit::Password);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_newAccount_clicked()
{
    this -> close();
    newAccount *w = new newAccount(this);
    w -> show();
    return;
}

void MainWindow::on_showPassword_clicked()
{
    passwordVisible = !passwordVisible;

    if (passwordVisible)
    {
        ui -> lineEdit_2 -> setEchoMode(QLineEdit::Normal);
        ui -> showPassword -> setText("Ukryj klucz");
        return;
    } else
    {
        ui -> lineEdit_2 -> setEchoMode(QLineEdit::Password);
        ui -> showPassword -> setText("Pokaż klucz");
        return;
    }
    return;
}

void MainWindow::on_confirm_clicked()
{
    cinLogin = ui -> lineEdit_1 -> text();
    cinPassword = ui -> lineEdit_2 -> text();
    path = cinLogin + ".db";

    if (cinLogin.isEmpty())         {QMessageBox::critical(nullptr, "Błąd!", "Wpisz login!");           return;}
    if (cinPassword.isEmpty())      {QMessageBox::critical(nullptr, "Błąd!", "Wpisz hasło!");           return;}
    if (!QFile::exists(path))       {QMessageBox::critical(nullptr, "Błąd!", "Konto nie istnieje!");    return;}

    encrypt e;
    hashedCinPassword = e.makeKey(cinPassword).toHex();
    dataBase dB(cinLogin);
    dbKey = dB.searchPassword(keyId);

    if (hashedCinPassword != dbKey) {QMessageBox::critical(nullptr, "Błąd!", "Niepoprawne hasło!");     return;}

    this -> close();
    realMainWindow *w = new realMainWindow(cinLogin);
    w -> show();
    return;
}
