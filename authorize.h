#ifndef AUTHORIZE_H
#define AUTHORIZE_H

#include <QWidget>
#include <QString>
#include <QMessageBox>

namespace Ui {
class authorize;
}

class authorize : public QWidget
{
    Q_OBJECT

    friend class accountInfo;
    friend class realMainWindow;

public:
    explicit authorize(QString &l, QWidget *prevWidget = nullptr, QWidget *parent = nullptr);
    ~authorize();

private slots:
    void on_showPassword_clicked();
    void on_confirm_clicked();
    void on_cancel_clicked();

signals:
    void authorized(bool verified);

private:
    Ui::authorize *ui;
    QWidget *prev;

    int keyID = 1;
    bool passwordVisible = false;

    QString path;
};

#endif // AUTHORIZE_H
