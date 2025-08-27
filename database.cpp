#include "database.h"

#include <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QFile>
#include <QMessageBox>

dataBase::dataBase(QString &l){
    dbfile = l + ".db";
}


bool dataBase::open(){
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbfile);

    if (!db.open())
    {
        qDebug() << "Błąd otwarcia bazy:" << db.lastError().text();
        return false;
    }
    qDebug() <<"dbopen: " << dbfile;
    return db.open();
}

bool dataBase::create()
{
    if (QFile::exists(dbfile)) {    QMessageBox::critical(nullptr, "Błąd!", "Konto o podanym loginie już istnieje!");    return false;}

    open();
    QSqlQuery query;

    if (!query.exec("CREATE TABLE IF NOT EXISTS hasla ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "Nazwa TEXT, "
                    "Login TEXT, "
                    "Haslo TEXT, "
                    "URL TEXT) ")) {
        qDebug() << "Błąd tworzenia tabeli:" << query.lastError().text();
    }

    qDebug() << "Baza danych gotowa" << dbfile;
    return true;
}

bool dataBase::write(QString &name, QString &login, QString &password, QString &URL)
{
    open();

    QSqlQuery query;
    if (!query.prepare("INSERT INTO hasla (Nazwa, Login, Haslo, URL) "
                       "VALUES (:nazwa, :login, :haslo, :url)")) {
        qDebug() << "Prepare error:" << query.lastError().text();
        return false;
    }

    query.bindValue(":nazwa", name);
    query.bindValue(":login", login);
    query.bindValue(":haslo", password);
    query.bindValue(":url",   URL);

    if (!query.exec()) {
        qDebug() << "Błąd INSERT:" << query.lastError().text();
        return false;
    }

    qDebug() << "Dopisano tekst do bazy:" << password;
    return true;
}

QString dataBase::searchPassword(int &id)
{
    open();

    QSqlQuery query;
    query.prepare("SELECT Haslo FROM hasla WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Błąd SELECT:" << query.lastError().text();
        return QString();
    }

    if (query.next()) return query.value(0).toString();

    return QString();
}
