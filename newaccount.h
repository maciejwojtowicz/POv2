#ifndef NEWACCOUNT_H
#define NEWACCOUNT_H

#include <QWidget>
#include <QString>

namespace Ui {
class newAccount;
}

class newAccount : public QWidget
{
    Q_OBJECT

    friend class dataBase;
    friend class encrypt;

public:
    explicit newAccount(QWidget *parent = nullptr);
    ~newAccount();

private slots:
    void on_pushButton_2_clicked();
    void on_pushButton_clicked();
    void on_pushButton_3_clicked();

private:
    Ui::newAccount *ui;

    QByteArray hashedPassword;
    QString empty  = "";
    QString login;
    QString key;
    QString repKey;
    bool passwordVisible = false;
    void sendLogin();
};

#endif // NEWACCOUNT_H
