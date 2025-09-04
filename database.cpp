#include "database.h"

#include <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QFile>
#include <QMessageBox>
#include <QDateTime>

dataBase::dataBase(QString &l)
{
    dbfile = l + ".db";
}


bool dataBase::open()
{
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
    if (QFile::exists(dbfile))  {QMessageBox::critical(nullptr, "Błąd!", "Konto o podanym loginie już istnieje!");    return false;}

    open();
    QSqlQuery query;

    if (!query.exec("CREATE TABLE IF NOT EXISTS hasla ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "Nazwa TEXT, "
                    "Login TEXT, "
                    "Haslo TEXT, "
                    "hashedPassword TEXT, "
                    "URL TEXT, "
                    "Data_utworzenia TEXT, "
                    "Godzina TEXT, "
                    "Dodatkowe TEXT) ")) {
        qDebug() << "Błąd tworzenia tabeli:" << query.lastError().text();
    }

    qDebug() << "Baza danych gotowa" << dbfile;
    return true;
}

bool dataBase::write(QString &name, QString &login, QByteArray &password, QString &URL, QString info)
{
    open();

    QString haslo = "";
    for (int i = 0; i < password.length() * 2; i++){ haslo.append("•"); }

    QString Date = QDateTime::currentDateTime().toString("dd-MM-yyyy");
    QString Hour = QDateTime::currentDateTime().toString("HH:mm:ss");

    QSqlQuery query;
    if (!query.prepare("INSERT INTO hasla (Nazwa, Login, Haslo, hashedPassword, URL, Data_utworzenia, Godzina, Dodatkowe) "
                       "VALUES (:nazwa, :login, :haslo, :hashedPassword, :url, :data, :godzina, :dodatkowe)")) {
        qDebug() << "Prepare error:" << query.lastError().text();
        return false;
    }

    query.bindValue(":nazwa", name);
    query.bindValue(":login", login);
    query.bindValue(":haslo", haslo);
    query.bindValue(":hashedPassword", password);
    query.bindValue(":url", URL);
    query.bindValue(":data", Date);
    query.bindValue(":godzina", Hour);
    query.bindValue(":dodatkowe", info);

    if (!query.exec()) {
        qDebug() << "Błąd INSERT:" << query.lastError().text();
        return false;
    }

    qDebug() << "Dopisano tekst do bazy:" << password;
    return true;
}

void dataBase::deleteAccount()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (db.isOpen()) {
        db.close();
        qDebug() << "Baza została zamknięta.";
    }
    qDebug() << QFile::remove(dbfile);
    qDebug() << "usunieto plik";
}

void dataBase::deletePassword(int &id)
{
    open();

    QSqlQuery query;
    query.prepare("DELETE FROM hasla WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Błąd usuwania:" << query.lastError().text();
    } else {
        qDebug() << "Usunięto rekord o id:" << id;
    }
}

QByteArray dataBase::searchPassword(int &id)
{
    open();

    QSqlQuery query;

    query.prepare("SELECT hashedPassword FROM hasla WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Błąd SELECT:" << query.lastError().text();
        return QByteArray();
    }

    if (query.next()) return query.value(0).toByteArray();

    return QByteArray();
}

QString dataBase::search(int &id, QString &what)
{
    QSqlQuery query;
    QString q = "SELECT " + what + " FROM hasla WHERE id = :id";
    query.prepare(q);
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Błąd SELECT:" << query.lastError().text();
        return QString();
    }

    if (query.next()) return query.value(0).toString();

    return QString();
}
