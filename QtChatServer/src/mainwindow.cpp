#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QItemDelegate>
#include <QComboBox>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , net(new NetServer)
    , db(new Database)
    , log(new Logger)
    , chats(new ChatServer(net, db))
{
    ui->setupUi(this);

    connect(log, &Logger::showLog, this, &MainWindow::showLog);
    connect(net, &NetServer::wrLog, log, &Logger::writeLog);
    connect(db, &Database::wrLog, log, &Logger::writeLog);
    connect(chats, &ChatServer::wrLog, log, &Logger::writeLog);
    connect(this, &MainWindow::wrLog, log, &Logger::writeLog);
    connect(chats, &ChatServer::usersViewUpdate, this, &MainWindow::usersViewUpdate);
    connect(chats, &ChatServer::messagesViewUpdate, this, &MainWindow::messagesViewUpdate);
    connect(net, &NetServer::login, this, &MainWindow::usersViewUpdate);
    connect(net, &NetServer::signUp, this, &MainWindow::usersViewUpdate);
    connect(net, &NetServer::clientDisconnected, this, &MainWindow::usersViewUpdate);
    connect(ui->usersView, &QTableView::doubleClicked, this, &MainWindow::onCellDoubleClicked);

    net->start();
    db->connection();
    chats->getUsersList();

    // Редактируемый список пользователей /////////////////////////////////////////////
    model_u = new TableModel_U(this, db->database());
    model_u->setTable("users");
    model_u->select();
    model_u->setHeaderData(1, Qt::Horizontal, tr("Login"));
    model_u->setHeaderData(3, Qt::Horizontal, tr("Name"));
    model_u->setHeaderData(4, Qt::Horizontal, tr("Status"));
    model_u->setHeaderData(5, Qt::Horizontal, tr("Socket descriptor"));
    model_u->setEditStrategy(QSqlTableModel::OnFieldChange);
    model_u->setHeaderData(4, Qt::Horizontal, tr("To change user's status, select value from combobox"), Qt::ToolTipRole);
    model_u->setHeaderData(5, Qt::Horizontal, tr("To disable user, double-click on cell with descriptor"), Qt::ToolTipRole);
    ui->usersView->setModel(model_u);
    ComboBoxDelegate *delegate = new ComboBoxDelegate(ui->usersView);
    ui->usersView->setItemDelegateForColumn(4, delegate);
    ui->usersView->setColumnHidden(0, true);
    ui->usersView->setColumnHidden(2, true);
    ui->usersView->setItemDelegateForColumn(5, new QStyledItemDelegate());
    ui->usersView->verticalHeader()->setDefaultSectionSize(15);
    ui->usersView->setSortingEnabled(true);

    // Сисок сообщений ////////////////////////////////////////////////////////////////
    model_m = new TableModel_M(this, db->database());
    m_query = "SELECT m.`id`, m.`msg_text`, u.login AS `login1`, u2.login AS `login2`, ";
    m_query += "m.`msg_status`, m.`msg_timestamp` FROM messages m LEFT JOIN users u ON u.id = m.msg_from ";
    m_query += "LEFT JOIN users u2 ON u2.id = m.msg_to";
    model_m->setQuery(m_query);
    model_m->setHeaderData(1, Qt::Horizontal, tr("Message text"));
    model_m->setHeaderData(2, Qt::Horizontal, tr("From"));
    model_m->setHeaderData(3, Qt::Horizontal, tr("To"));
    model_m->setHeaderData(4, Qt::Horizontal, tr("Message status"));
    model_m->setHeaderData(5, Qt::Horizontal, tr("Date_Time"));
    ui->messagesView->setModel(model_m);
    ui->messagesView->setColumnHidden(0, true);
    ui->messagesView->horizontalHeader()->moveSection(1, 5);
    ui->messagesView->horizontalHeader()->moveSection(4, 1);
    ui->messagesView->horizontalHeader()->setStretchLastSection(true);
    ui->messagesView->setWordWrap(true);
    ui->messagesView->resizeColumnToContents(5);
    ui->messagesView->verticalHeader()->setDefaultSectionSize(15);
    for (int i = 0; i < model_m->rowCount()-1; i++)
        ui->messagesView->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    proxyModel_M = new QSortFilterProxyModel(this);
    proxyModel_M->setSourceModel(model_m);
    ui->messagesView->setModel(proxyModel_M);
    ui->messagesView->setSortingEnabled(true);

    this->setWindowTitle(tr("Chat Qt Server"));
    ui->statusbar->showMessage(tr("Server listening port: ") + net->getPortNumber());
}

MainWindow::~MainWindow()
{
    delete model_u;
    delete model_m;
    emit wrLog(curDateTime() + " Server stopped");
    delete ui;
}

void MainWindow::showLog(const QString& logStr){
    ui->logView->append(logStr);
}

void MainWindow::usersViewUpdate(){
    model_u->select();
    ui->usersView->update();
}

void MainWindow::messagesViewUpdate(){
    model_m->setQuery(m_query);
    ui->messagesView->update();
}

void MainWindow::on_actionExit_triggered(){
    QApplication::quit();
}

void MainWindow::onCellDoubleClicked(const QModelIndex &index){
    if (index.column() == 5){
        if (index.isValid()) {
            QVariant value = model_u->data(index, Qt::DisplayRole);
            if (value.isValid() && value.toInt() != 0) {
                chats->disconnectClient(value.toInt());
            }
        }
        usersViewUpdate();
    }
}
