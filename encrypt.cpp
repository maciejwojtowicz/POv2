#include "encrypt.h"

encrypt::encrypt()
{

}


QByteArray encrypt::makeKey(QString &password)
{
    return QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
}

QByteArray encrypt::xorEncrypt(const QByteArray &data, const QByteArray &key)
{
    QByteArray result;

    for (int i = 0; i < data.size(); i++)
    {
        result.append(data[i] ^ key[i % key.size()]);
    }
    return result;
}
