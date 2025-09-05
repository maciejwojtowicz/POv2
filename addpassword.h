#ifndef ADDPASSWORD_H
#define ADDPASSWORD_H

#include <QWidget>
#include <QString>
#include <QMessageBox>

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
    void on_confirm_clicked();
    void on_showPassword_clicked();
    void on_cancel_clicked();

private:
    Ui::addPassword *ui;
    QWidget *prev;

    bool passwordVisible = false;
    int keyId = 1;

    QByteArray xorPassword;

    QString path;
    QString name;
    QString login;
    QString password;
    QString repPassword;
    QString key;
    QString URL;
    QString addInfo;
};

#endif // ADDPASSWORD_H
