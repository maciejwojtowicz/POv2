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
    friend class accountInfo;
    friend class authorize;

public:
    dataBase(QString &l);

private:
    QString dbfile;
    QString key;
    QString id1Password;

    QByteArray searchPassword(int &id);
    QString search(int &id, QString &what);

    QSqlDatabase db;

    bool open();
    bool create();
    bool write(QString &name, QString &login, QByteArray &password, QString &URL, QString info);
    void deleteAccount();
    void deletePassword(int &id);
};

#endif // DATABASE_H
