#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "startscreen.h"
#include "config.h"
#include <QTimer>

MainWindow::MainWindow(NetClient* net_ptr, ChatClient* chat_ptr, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , net(net_ptr)
    , chat(chat_ptr)
{
    ui->setupUi(this);

    connect(chat, &ChatClient::userUpdate, this, &MainWindow::userUpdate);
    connect(chat, &ChatClient::messageListUpdate, this, &MainWindow::messageListUpdate);
    connect(this, &MainWindow::initialized, this, &MainWindow::init);
    connect(net, &NetClient::userListUpdate, this, &MainWindow::userListUpdate);

    // ui->userListLabel->setStyleSheet("font-weight: bold;");
    // ui->messageListLabel->setStyleSheet("font-weight: bold;");
    ui->userList->setStyleSheet("QListWidget {padding: 5px;} QListWidget::item { margin: 5px; }");
    ui->messageList->setStyleSheet("QListWidget {padding: 7px;} QListWidget::item { margin: 7px; }");

    this->setWindowTitle(tr("Chat Qt"));
    emit initialized();
}

MainWindow::~MainWindow()
{
    delete ui;
}

MainWindow *MainWindow::createClient(){
    StartScreen s;
    auto result = s.exec();
    if(result == QDialog::Rejected)
    {
        return nullptr;
    }
    auto w = new MainWindow(s.getNet(), s.getChat());
    w->setAttribute(Qt::WA_DeleteOnClose);
    return w;
}

void MainWindow::init(){
    ui->userList->addItem("All");
    ui->userList->setCurrentRow(0);
    m_userForChatId = 0;
    chat->getUserList();

    QTimer::singleShot(1000, this, [=]() {
        loadData();
    });
}

void MainWindow::selectMessageForList(int userId){
    ui->messageList->clear();
    for (auto& message : chat->messageList()){
        if (userId == 0){
            if (message.getTo() == userId){
                QListWidgetItem* item = new QListWidgetItem(showDateTimeFromSecs(message.getTime()) + " " +
                                         chat->getUserById(message.getFrom())->getUserName() +
                                         "> " + message.getText());
                if (message.getFrom() == chat->getCurrentUser()->getUserId())
                    item->setForeground(QColor(0,0,204));
                ui->messageList->addItem(item);
            }
        }
        else if ((message.getFrom() == chat->getCurrentUser()->getUserId() && message.getTo() == userId) ||
                   (message.getFrom() == userId && message.getTo() == chat->getCurrentUser()->getUserId())){
            QListWidgetItem* item = new QListWidgetItem(showDateTimeFromSecs(message.getTime()) + " " +
                                     chat->getUserById(message.getFrom())->getUserName() +
                                     "> " + message.getText());
            if (message.getFrom() == chat->getCurrentUser()->getUserId())
                item->setForeground(QColor(0,0,204));
            ui->messageList->addItem(item);
        }
    }
}

void MainWindow::userUpdate(std::shared_ptr<User> user){
    QListWidgetItem *item = new QListWidgetItem(user->getUserName() + " (" + user->getUserLogin() + ")");
    item->setData(Qt::UserRole, QVariant::fromValue(user));
    if (user->getSocketDescriptor() > 0)
        item->setBackground(QColor(204,255,204));
    ui->userList->addItem(item);
}

void MainWindow::userListUpdate(){
    chat->userListClear();
    ui->userList->clear();
    ui->userList->addItem("All");
    //ui->userList->setCurrentRow(0);
    //m_userForChatId = 0;
    chat->getUserList();
}

void MainWindow::messageListUpdate(Message message){
    selectMessageForList(m_userForChatId);
}

void MainWindow::on_actionExit_triggered(){
    QApplication::quit();
}

void MainWindow::on_sendMessage_clicked(){
    chat->addMessage(ui->messageEdit->text());
    ui->messageEdit->clear();
}

void MainWindow::on_messageEdit_returnPressed(){
    chat->addMessage(ui->messageEdit->text());
    ui->messageEdit->clear();
}

void MainWindow::on_actionGetUserList_triggered(){ // Кнопка для подстраховки
    userListUpdate();
}

void MainWindow::on_actionGetMessageList_triggered(){ // Кнопка для подстраховки
    chat->setCurrentUser();
    if (chat->getCurrentUser())
        ui->statusbar->showMessage(tr("server ip: ") + net->socket->peerName() +
                               "   " + tr("Current user: ") + chat->getCurrentUser()->getUserName() +
                               " (" + chat->getCurrentUser()->getUserLogin() + ")",0);
    else {
        QMessageBox::critical(this, tr("Error"), tr("Current user has not been identified. "
                                                    "Select Overload data from the menu"));
        return;
    }
    chat->messageListClear();
    chat->getMessageList();
    selectMessageForList(0);
}

void MainWindow::on_userList_itemClicked(QListWidgetItem *item){
    int userId;
    if (item->text() == "All") userId = 0;
    else {
        std::shared_ptr<User> user = item->data(Qt::UserRole).value<std::shared_ptr<User>>();
        userId = user->getUserId();
    }
    chat->setUserForChat(userId);
    m_userForChatId = userId;
    selectMessageForList(m_userForChatId);
}

void MainWindow::loadData(){
    chat->setCurrentUser();
    if (chat->getCurrentUser())
        ui->statusbar->showMessage(tr("server ip: ") + net->socket->peerName() +
                                       "   " + tr("Current user: ") + chat->getCurrentUser()->getUserName() +
                                       " (" + chat->getCurrentUser()->getUserLogin() + ")",0);
    else {
        QMessageBox::critical(this, tr("Error"), tr("Current user has not been identified. "
                                                    "Select Overload data from the menu"));
        return;
    }
    chat->messageListClear();
    chat->getMessageList();
    selectMessageForList(0);
}
