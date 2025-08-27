#include "realmainwindow.h"
#include "ui_realmainwindow.h"

#include "addpassword.h"
#include "database.h"

#include <QString>
#include <QSqlTableModel>
#include <QTableView>
#include <QSqlError>
#include <QDebug>


realMainWindow::realMainWindow(QString &l, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::realMainWindow)
{
    ui -> setupUi(this);

    login = l;

    dataBase dB(login);
    dB.open();

    QSqlTableModel *model = new QSqlTableModel(this, dB.db);
    model -> setTable("hasla");
    model -> setEditStrategy(QSqlTableModel::OnFieldChange);
    model -> select();

    model -> setHeaderData(1, Qt::Horizontal, "Nazwa");
    model -> setHeaderData(2, Qt::Horizontal, "Login");
    model -> setHeaderData(3, Qt::Horizontal, "Hasło");
    model -> setHeaderData(4, Qt::Horizontal, "URL");

    ui -> tableView -> setModel(model);
    ui -> tableView -> setColumnHidden(0, true);
    ui -> tableView -> setColumnHidden(3, true);
    ui -> tableView -> setRowHidden(0,true);
    ui -> tableView -> setEditTriggers(QAbstractItemView::NoEditTriggers);
}

realMainWindow::~realMainWindow()
{
    delete ui;
}


void realMainWindow::on_pushButton_clicked()
{
    this -> close();
    addPassword *a = new addPassword(login);
    a -> show();
}

void realMainWindow::on_pushButton_2_clicked()
{
    this -> close();
    realMainWindow *w = new realMainWindow(login);
    w -> show();
}

void realMainWindow::on_pushButton_3_clicked()
{

}
