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
    friend class realMainWindow;
    friend class authorize;

public:
    encrypt();

private:
    QString cinPassword;
    QString key;

    QByteArray makeKey(QString &password);
    QByteArray xorEncrypt(const QByteArray &data, const QByteArray &key);
};

#endif // ENCRYPT_H
