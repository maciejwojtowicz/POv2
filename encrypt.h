#ifndef ENCRYPT_H
#define ENCRYPT_H

#include <QString>
#include <QByteArray>
#include <QCryptographicHash>

class encrypt
{
    friend class newAccount;
    friend class dataBase;
    friend class MainWindow;
    friend class addPassword;

public:
    encrypt();

private:
    QString cinPassword;
    QString key;

    QByteArray makeKey(QString &password);
    QString xorEncrypt(QString &data, QString &key);
};

#endif // ENCRYPT_H
