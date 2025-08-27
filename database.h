#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QSqlDatabase>

class dataBase
{
    friend class encrypt;
    friend class newAccount;
    friend class realMainWindow;
    friend class addPassword;
    friend class MainWindow;

public:
    dataBase(QString &l);

private:
    QString dbfile;
    QString key;
    QString id1Password;

    QString searchPassword(int &id);

    QSqlDatabase db;

    bool open();
    bool create();
    bool write(QString &name, QString &login, QString &password, QString &URL);
    bool authorize(QString &cinPassword);
};

#endif // DATABASE_H
