#include "chatserver.h"

using namespace std;

ChatServer::ChatServer(NetServer* net_ptr, Database* db_ptr, QObject *parent)
    : QObject{parent}
    , net(net_ptr)
    , db(db_ptr)
    , log(new Logger)
{
    connect(this, &ChatServer::wrLog, log, &Logger::writeLog);
    connect(net, &NetServer::sendUsersList, this, &ChatServer::sendUsersList);
    connect(net, &NetServer::sendMessagesList, this, &ChatServer::sendMessagesList);
    connect(net, &NetServer::login, this, &ChatServer::login);
    connect(net, &NetServer::signUp, this, &ChatServer::signUp);
    connect(net, &NetServer::addMessage, this, &ChatServer::addMessage);
    connect(net, &NetServer::clientDisconnected, this, &ChatServer::clientDisconnected);
    connect(this, &ChatServer::initialized, this, &ChatServer::init);
    emit initialized();
}

void ChatServer::init(){
    QTimer::singleShot(1000, this, [=]() {
        for (auto& user : m_users)
            user->setSocketDescriptor(0);
    });
}

void ChatServer::getUsersList(){
    QVector<QString> usersTable;
    int num_rows = 0, num_fields = 0;
    QString getUsersfromDB = "SELECT * FROM users ORDER BY id;";
    usersTable = db->getRequest(getUsersfromDB, num_rows, num_fields);
    int j = 0;
    for (int i = 0; i < num_rows; i++) {
        shared_ptr<User> user(new User(usersTable[j].toInt(), usersTable[j + 1],
                                       usersTable[j + 2], usersTable[j + 3],
                                       usersTable[j + 4].toUInt(), usersTable[j + 5].toUInt()));
        m_users.push_back(user);
        j += num_fields;
    }
}

void ChatServer::getMessagesList(){
    QVector<QString> messagesTable;
    int num_rows = 0, num_fields = 0;
    QString getMessagesfromBase = "SELECT * FROM messages ORDER BY id;";
    messagesTable = db->getRequest(getMessagesfromBase, num_rows, num_fields);
    int j = 0;
    for (int i = 0; i < num_rows; i++) {
        m_messages.push_back(Message(messagesTable[j].toInt(), messagesTable[j + 1], messagesTable[j + 2].toInt(),
                        messagesTable[j + 3].toInt(), messagesTable[j + 4].toInt(),
                        messagesTable[j + 5].toLongLong()));
        j += num_fields;
    }
}

void ChatServer::sendUsersList(QTcpSocket *socket){
    QVector<QString> usersTable;
    int num_rows = 0, num_fields = 0;
    QString msgType = QString::number(RequestAPI::UserList);
    QString getUsersfromDB = "SELECT * FROM users ORDER BY id;";
    usersTable = db->getRequest(getUsersfromDB, num_rows, num_fields);
    int j = 0;
    for (int i = 0; i < num_rows; i++) {
        QString netStr = msgType + "$$" + usersTable[j] + "$$" + usersTable[j + 1] + "$$" + usersTable[j + 2] +
                         "$$" + usersTable[j + 3] + "$$" + usersTable[j + 4] + "$$" + usersTable[j + 5];
        net->sendMsg(netStr, socket);
        j += num_fields;
    }
}

void ChatServer::sendMessagesList(QTcpSocket *socket){
    QString userId = QString::number(getUserBySd(socket->socketDescriptor())->getUserId());
    QVector<QString> messagesTable;
    int num_rows = 0, num_fields = 0;
    QString msgType = QString::number(RequestAPI::MessageList);
    QString getMessagesfromBase = "SELECT * FROM messages WHERE msg_from = " +
                                  userId + " OR (msg_to = " + userId +
                                  " OR msg_to = 0)	ORDER BY msg_timestamp;";
    messagesTable = db->getRequest(getMessagesfromBase, num_rows, num_fields);
    int j = 0;
    for (int i = 0; i < num_rows; i++) {
        QString netStr = msgType + "$$" + messagesTable[j] + "$$" + messagesTable[j + 1] + "$$" +
                         messagesTable[j + 2] + "$$" + messagesTable[j + 3] + "$$" + messagesTable[j + 4] +
                         "$$" + messagesTable[j + 5];
        net->sendMsg(netStr, socket);
        j += num_fields;
    }
}

void ChatServer::login(QTcpSocket *socket){
    QString login = net->getMsg().split("$$")[1];
    QString passHash = net->getMsg().split("$$")[2];
    m_currentUser = getUserByLogin(login);
    if (m_currentUser == nullptr) {
        net->sendMsg(QString::number(RequestAPI::Login) + "$$false", socket);
        return;
    }
    else {
        int num_rows = 0, num_fields = 0;
        QString getUserFromDB = "SELECT u.id, u.login, p.pwdhash, u.name, u.status FROM users u "
                                "JOIN pwdhashes p ON p.user_id = u.id WHERE u.login = '" + login + "';";
        QVector<QString> userDB = db->getRequest(getUserFromDB, num_rows, num_fields);
        if (userDB[2] == passHash && userDB[4].toInt() != -1) {
            QString addSdToDB = "UPDATE users SET socket_descriptor = " +
                                QString::number(socket->socketDescriptor()) +
                                " WHERE login = '" + login + "'";
            db->sendRequest(addSdToDB);
        } else if (userDB[4].toInt() == -1) {
            net->sendMsg(QString::number(RequestAPI::Login) + "$$blocked", socket);
            return;
        } else {
            net->sendMsg(QString::number(RequestAPI::Login) + "$$false", socket);
            return;
        }
    }
    net->sendMsg(QString::number(RequestAPI::Login) + "$$true$$" + login, socket);
    m_currentUser->setSocketDescriptor(socket->socketDescriptor());
    net->sendMsgToAll(QString::number(RequestAPI::UserListUpdate) + "$$");
    emit wrLog(curDateTime() + " User with login " + m_currentUser->getUserLogin() + " logged");
}

void ChatServer::signUp(QTcpSocket *socket){
    QString login = net->getMsg().split("$$")[1];
    QString passHash = net->getMsg().split("$$")[2];
    QString name = net->getMsg().split("$$")[3];
    if (getUserByLogin(login) || login == "all" || getUserByName(name) || name == "all") {
        net->sendMsg(QString::number(RequestAPI::Registration) + "$$exist", socket);
        emit wrLog(curDateTime() + " Login " + login + " is already in db");
    }
    else {
        QString addUserToDB1 = "INSERT INTO users(login, name, password, socket_descriptor) VALUES ('" +
                               login + "', '" + name + "', '0', " + QString::number(socket->socketDescriptor()) + ");";
        QString addUserToDB2 = "INSERT INTO pwdhashes (user_id, pwdhash) SELECT id, '" +
                               passHash + "' FROM users " + "WHERE login = '" + login + "';";
        db->sendRequest(addUserToDB1);
        db->sendRequest(addUserToDB2);

        net->sendMsg(QString::number(RequestAPI::Registration) + "$$success$$" + login, socket);
        int num_rows = 0, num_fields = 0;
        QString getUserFromDB = "SELECT u.id, u.login, p.pwdhash, u.name, u.status FROM users u "
                                "JOIN pwdhashes p ON p.user_id = u.id WHERE u.login = '" + login + "';";
        QVector<QString> userDB = db->getRequest(getUserFromDB, num_rows, num_fields);
        shared_ptr<User> user(new User(userDB[0].toInt(), userDB[1], userDB[2],
                                       userDB[3], userDB[4].toInt(), socket->socketDescriptor()));
        m_users.push_back(user);
        net->sendMsgToAll(QString::number(RequestAPI::UserListUpdate) + "$$");
        emit wrLog(curDateTime() + " User with login " + login + " has registered");
        emit usersViewUpdate();
    }
}

void ChatServer::addMessage(QTcpSocket *socket){
    QString text = net->getMsg().split("$$")[1];
    QString from = net->getMsg().split("$$")[2];
    QString to = net->getMsg().split("$$")[3];
    QString addMessageToDB = "INSERT INTO messages(msg_text, msg_from, msg_to, msg_timestamp) VALUES('" +
                            text + "', '" + from + "', '" + to + "', UNIX_TIMESTAMP(now()));";
    db->sendRequest(addMessageToDB);

    QString msgType = QString::number(RequestAPI::AddMessage);
    int num_rows = 0, num_fields = 0;
    QString getMessagesfromBase = "SELECT * FROM messages WHERE id = (SELECT max(id) FROM messages "
                                  "WHERE msg_from = " + from + " AND msg_to = " + to + ");";
    QVector<QString> messageDB = db->getRequest(getMessagesfromBase, num_rows, num_fields);
    QString netStr = msgType + "$$" + messageDB[0] + "$$" + messageDB[1] + "$$" +
                     messageDB[2] + "$$" + messageDB[3] + "$$" + messageDB[4] +
                     "$$" + messageDB[5];
    if (to.toInt() == 0)
        net->sendMsgToAll(netStr);
    else {
        int to_socketDscriptor = getUserById(to.toInt())->getSocketDescriptor();
        net->sendMsg(netStr, socket);
        if (to != from)
            net->sendMsgTo(netStr, to_socketDscriptor);
    }
    emit wrLog(curDateTime() + " Message from user with login " + getUserById(from.toInt())->getUserLogin() +
               " has been added");
    emit messagesViewUpdate();
}

void ChatServer::clientDisconnected(){ // обнудяем удаленный сокет в m_users и в базе
    QVector<int> sdFromUsers, sdFromSockets;
    for (auto& socket : net->getSockets()){
        sdFromSockets.append(socket->socketDescriptor());
    }
    if (!sdFromSockets.empty()){
        for (auto& user : m_users)
            if (user->getSocketDescriptor() != 0)
                sdFromUsers.append(user->getSocketDescriptor());
        int sd = findDiff(sdFromUsers, sdFromSockets);
        for (auto& user : m_users)
            if (user->getSocketDescriptor() == sd)
                user->setSocketDescriptor(0);
        QString deleteSdFromDB = "UPDATE users SET socket_descriptor = 0 WHERE socket_descriptor = " +
                                QString::number(sd) + ";";
        db->sendRequest(deleteSdFromDB);
        net->sendMsgToAll(QString::number(RequestAPI::UserListUpdate) + "$$");
    } else {
        for (auto& user : m_users)
            user->setSocketDescriptor(0);
        QString deleteSdFromDB = "UPDATE users SET socket_descriptor = 0 WHERE socket_descriptor > 0;";
        db->sendRequest(deleteSdFromDB);
    }
}

void ChatServer::disconnectClient(qintptr socketDescriptor){
    net->disconnectClient(socketDescriptor);
    clientDisconnected();
}

shared_ptr<User> ChatServer::getUserById(const int& id) const {
    for (auto& user : m_users) {
        if (id == user->getUserId()) return user;
    }
    return nullptr;
}

shared_ptr<User> ChatServer::getUserByLogin(const QString& login) const {
    for (auto& user : m_users) {
        if (login == user->getUserLogin()) return user;
    }
    return nullptr;
}

shared_ptr<User> ChatServer::getUserByName(const QString& name) const {
    for (auto& user : m_users) {
        if (name == user->getUserName()) return user;
    }
    return nullptr;
}

std::shared_ptr<User> ChatServer::getUserBySd(const int &sd) const{
    for (auto& user : m_users) {
        if (sd == user->getSocketDescriptor()) return user;
    }
    return nullptr;
}
