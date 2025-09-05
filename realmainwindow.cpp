#include "realmainwindow.h"
#include "ui_realmainwindow.h"

#include "addpassword.h"
#include "database.h"
#include "encrypt.h"
#include "accountinfo.h"
#include "authorize.h"


realMainWindow::realMainWindow(QString &l, QWidget *parent)
    : QWidget(parent), ui(new Ui::realMainWindow)
{
    ui -> setupUi(this);

    login = l;
    loadModel();

    ui -> date     -> setText("");
    ui -> hour     -> setText("");
    ui -> name     -> setText("");
    ui -> login    -> setText("");
    ui -> password -> setText("");
    ui -> add      -> setText("");
    ui -> message  -> setText("");
    ui -> URL      -> setText("");
}

realMainWindow::~realMainWindow()
{
    delete ui;
}


void realMainWindow::loadModel(){
    dataBase dB(login);
    dB.open();

    QSqlTableModel *model = new QSqlTableModel(this, dB.db);
    model -> setTable("hasla");
    model -> setEditStrategy(QSqlTableModel::OnFieldChange);
    model -> select();
    model -> setHeaderData(1, Qt::Horizontal, "Nazwa");
    model -> setHeaderData(2, Qt::Horizontal, "Login");
    model -> setHeaderData(3, Qt::Horizontal, "Hasło");
    model -> setHeaderData(5, Qt::Horizontal, "URL");

    ui -> tableView -> setModel(model);
    ui -> tableView -> setColumnHidden(0, true);
    ui -> tableView -> setColumnHidden(4, true);
    ui -> tableView -> setColumnHidden(6, true);
    ui -> tableView -> setColumnHidden(7, true);
    ui -> tableView -> setDragDropMode(QAbstractItemView::NoDragDrop);
    ui -> tableView -> setDragEnabled(false);
    ui -> tableView -> setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui -> tableView -> setRowHidden(0, true);
    ui -> tableView -> setSelectionMode(QAbstractItemView::SingleSelection);
    ui -> tableView -> setSelectionBehavior(QAbstractItemView::SelectRows);
    ui -> tableView -> verticalHeader() -> setVisible(false);

    ui -> showInfo       -> setEnabled(false);
    ui -> copyPassword   -> setEnabled(false);
    ui -> deletePassword -> setEnabled(false);

    connect(ui -> tableView -> selectionModel(), &QItemSelectionModel::selectionChanged, this, [this] {
        ui -> showInfo       -> setEnabled(true);
        ui -> copyPassword   -> setEnabled(true);
        ui -> deletePassword -> setEnabled(true);
    });
    return;
}

void realMainWindow::searchid()
{
    QModelIndex index = ui -> tableView -> currentIndex();
    if (!index.isValid()) {qDebug() << "Nic nie zaznaczono!";return;}
    int row = index.row();

    QAbstractItemModel *model = ui -> tableView -> model();
    id = model -> data(model->index(row, 0)).toInt();

    qDebug() << "ID zaznaczonego wiersza to:" << id;
    return;
}

void realMainWindow::on_addPassword_clicked()
{
    this -> close();
    addPassword *a = new addPassword(login, this);
    a -> show();
    return;
}

void realMainWindow::on_refresh_clicked()
{
    loadModel();
    ui -> message -> setText("Lista odświeżona!");
    return;
}

void realMainWindow::on_copyPassword_clicked()
{
    searchid();

    encrypt e;
    dataBase dB(login);
    dB.open();

    QByteArray tempKey = dB.searchPassword(keyID);
    QByteArray tempPassword = dB.searchPassword(id);
    QByteArray decryptedPassword = e.xorEncrypt(tempPassword,tempKey);

    QClipboard *clipboard = QGuiApplication::clipboard();
    clipboard -> setText(decryptedPassword);

    ui -> message -> setText("Hasło skopiowane!");

    qDebug() << "skopiowane haslo:" << decryptedPassword;
    qDebug() << "temp haslo:" << tempPassword;
    return;
}

void realMainWindow::on_aboutAcc_clicked()
{
    this -> close();
    accountInfo *w = new accountInfo(login, this);
    w -> show();
    return;
}

void realMainWindow::on_showInfo_clicked()
{
    searchid();
    dataBase dB(login);
    dB.open();

    QString date     = "Data_utworzenia";
    QString hour     = "Godzina";
    QString name     = "Nazwa";
    QString login    = "Login";
    QString password = "Haslo";
    QString add      = "Dodatkowe";
    QString URL      = "URL";

    ui -> date     -> setText("Data utworzenia: "      + dB.search(id, date    ));
    ui -> hour     -> setText("Godzina utworzenia: "   + dB.search(id, hour    ));
    ui -> name     -> setText("Nazwa hasła: "          + dB.search(id, name    ));
    ui -> login    -> setText("Login: "                + dB.search(id, login   ));
    ui -> password -> setText("Hasło: "                + dB.search(id, password));
    ui -> add      -> setText("Dodatkowe informacje: " + dB.search(id, add     ));
    ui -> URL      -> setText("URL: "                  + dB.search(id, URL     ));

    qDebug() << "id " <<id;
    qDebug() << dB.search(id, date);
    return;
}

void realMainWindow::on_deletePassword_clicked()
{
    searchid();

    this -> hide();

    authorize *au = new authorize(login, this);
    au -> show();

    connect(au, &authorize::authorized, this, [this](bool verified){
        dataBase dB(login);
        dB.deletePassword(id);
        ui -> message -> setText("Hasło usunięte!");
        loadModel();
        this -> show();
    });
    return;
}
