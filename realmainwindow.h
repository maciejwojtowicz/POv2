#ifndef REALMAINWINDOW_H
#define REALMAINWINDOW_H

#include <QWidget>
#include <QString>

namespace Ui {
class realMainWindow;
}

class realMainWindow : public QWidget
{
    Q_OBJECT


public:
    explicit realMainWindow(QString &l, QWidget *parent = nullptr);
    ~realMainWindow();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

private:
    Ui::realMainWindow *ui;

    QString login;
};

#endif // REALMAINWINDOW_H
