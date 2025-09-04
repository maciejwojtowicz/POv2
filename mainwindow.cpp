#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "database.h"
#include "newaccount.h"
#include "encrypt.h"
#include "realmainwindow.h"

#include <QMessageBox>
#include <QFile>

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


void MainWindow::on_pushButton_2_clicked()
{
    this -> close();
    newAccount *w = new newAccount;
    w -> show();
}

void MainWindow::on_pushButton_3_clicked()
{
    passwordVisible = !passwordVisible;

    if (passwordVisible)
    {
        ui -> lineEdit_2 -> setEchoMode(QLineEdit::Normal);
        ui -> pushButton_3 -> setText("Ukryj klucz");
        return;
    } else
    {
        ui -> lineEdit_2 -> setEchoMode(QLineEdit::Password);
        ui -> pushButton_3 -> setText("Pokaż klucz");
        return;
    }
}

void MainWindow::on_pushButton_clicked()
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
