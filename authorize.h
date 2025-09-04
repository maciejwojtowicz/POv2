#ifndef AUTHORIZE_H
#define AUTHORIZE_H

#include <QWidget>
#include <QString>

namespace Ui {
class authorize;
}

class authorize : public QWidget
{
    Q_OBJECT

public:
    explicit authorize(QString &l, QWidget *parent = nullptr);
    ~authorize();

private slots:
    void on_pushButton_clicked();
    bool on_pushButton_2_clicked();

private:
    Ui::authorize *ui;
    int keyID = 1;
    bool passwordVisible = false;
    QString path;
};

#endif // AUTHORIZE_H
