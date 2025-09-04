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
    explicit addPassword(QString &l, QWidget *prevWidget = nullptr, QWidget *parent = nullptr);
    ~addPassword();

private slots:
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();

private:
    Ui::addPassword *ui;
    QWidget *prev;

    bool passwordVisible = false;
    int keyId = 1;
    QString path;


    QString name;
    QString login;
    QString password;
    QString repPassword;
    QString key;
    QByteArray xorPassword;
    QString URL;
    QString addInfo;
};

#endif // ADDPASSWORD_H
