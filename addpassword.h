#ifndef ADDPASSWORD_H
#define ADDPASSWORD_H

#include <QWidget>
#include <QString>

namespace Ui {
class addPassword;
}

class addPassword : public QWidget
{
    Q_OBJECT

public:
    explicit addPassword(QString &l, QWidget *parent = nullptr);
    ~addPassword();

private slots:
    void on_pushButton_clicked();

private:
    Ui::addPassword *ui;

    int keyId = 1;
    QString path;

    QString name;
    QString login;
    QString password;
    QString repPassword;
    QString key;
    QString xorPassword;
    QString URL;
};

#endif // ADDPASSWORD_H
