#include "encrypt.h"


encrypt::encrypt()
{

}


QByteArray encrypt::makeKey(QString &password)
{
    return QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
}

QString encrypt::xorEncrypt(QString &data, QString &key)
{
    QByteArray d = data.toUtf8();
    QByteArray k = key.toUtf8();
    QByteArray result;
    for (int i = 0; i < data.size(); i++) {
        result.append(d[i] ^ k[i % k.size()]);
    }
    return QString(result.toHex());
}
