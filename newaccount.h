#ifndef NEWACCOUNT_H
#define NEWACCOUNT_H

#include <QWidget>
#include <QString>
#include <QDebug>
#include <QMessageBox>

namespace Ui {
class newAccount;
}

class newAccount : public QWidget
{
    Q_OBJECT

    friend class dataBase;

public:
    explicit newAccount(QWidget *prevWidget = nullptr, QWidget *parent = nullptr);
    ~newAccount();

private slots:
    void on_showPassword_clicked();
    void on_confirm_clicked();
    void on_cancel_clicked();

private:
    Ui::newAccount *ui;
    QWidget *prev;

    QByteArray hashedPassword;
    QString empty  = "";
    QString login;
    QString key;
    QString repKey;
    bool passwordVisible = false;
    void sendLogin();
};

#endif // NEWACCOUNT_H
