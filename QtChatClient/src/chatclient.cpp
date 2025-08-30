#include "chatclient.h"

ChatClient::ChatClient(NetClient* net_ptr, QObject *parent)
    : QObject(parent)
    , net(net_ptr)
{
    connect(net, &NetClient::userListResponse, this, &ChatClient::userListResponse);
    connect(net, &NetClient::messageListResponse, this, &ChatClient::messageListResponse);
    connect(net, &NetClient::messageResponse, this, &ChatClient::messageResponse);
    //connect(this, &ChatClient::initialized, this, &ChatClient::init);
    //emit initialized();
}

void ChatClient::getUserList(){
    QString code = QString::number(RequestAPI::UserList);
    net->sendMsg(code);
}

void ChatClient::getMessageList(){
    QString code = QString::number(RequestAPI::MessageList);
    net->sendMsg(code);
}

void ChatClient::userListResponse(){
    int id, status, sd;
    QString login, password, name;
    id = net->getMsg().split("$$")[1].toInt();
    login = net->getMsg().split("$$")[2];
    password = net->getMsg().split("$$")[3];
    name = net->getMsg().split("$$")[4];
    status = net->getMsg().split("$$")[5].toInt();
    sd = net->getMsg().split("$$")[6].toInt();
    std::shared_ptr<User> user(new User(id, login, password, name, status, sd));
    m_users.push_back(user);
    emit userUpdate(user);
}

void ChatClient::messageListResponse(){
    int id, from, to, status;
    QString text;
    std::time_t dateTime;
    id = net->getMsg().split("$$")[1].toInt();
    text = net->getMsg().split("$$")[2];
    from = net->getMsg().split("$$")[3].toInt();
    to = net->getMsg().split("$$")[4].toInt();
    status = net->getMsg().split("$$")[5].toInt();
    dateTime = net->getMsg().split("$$")[6].toLongLong();
    Message message(Message(id, text, from, to, status, dateTime));
    m_messages.push_back(message);
    emit messageListUpdate(message);
}

void ChatClient::messageResponse()
{
    int id, from, to, status;
    QString text;
    std::time_t dateTime;
    id = net->getMsg().split("$$")[1].toInt();
    text = net->getMsg().split("$$")[2];
    from = net->getMsg().split("$$")[3].toInt();
    to = net->getMsg().split("$$")[4].toInt();
    status = net->getMsg().split("$$")[5].toInt();
    dateTime = net->getMsg().split("$$")[6].toLongLong();
    Message message(Message(id, text, from, to, status, dateTime));
    m_messages.push_back(message);
    emit messageListUpdate(message);
}

void ChatClient::setUserForChat(int userId){
    m_userForChat = getUserById(userId);
}

// void ChatClient::init(){
//     //setCurrentUser(m_currentUserLogin);
// }

std::shared_ptr<User> ChatClient::getUserById(const int& id) const {
    for (auto& user : m_users) {
        if (id == user->getUserId()) return user;
    }
    return nullptr;
}

std::shared_ptr<User> ChatClient::getUserByLogin(const QString& login) const {
    for (auto& user : m_users) {
        if (login == user->getUserLogin()) return user;
    }
    return nullptr;
}

std::shared_ptr<User> ChatClient::getUserByName(const QString& name) const {
    for (auto& user : m_users) {
        if (name == user->getUserName()) return user;
    }
    return nullptr;
}

std::shared_ptr<User> ChatClient::getCurrentUser() const {
    return m_currentUser;
}

std::shared_ptr<User> ChatClient::getUserForChat() const {
    return m_userForChat;
}

QVector<std::shared_ptr<User> > ChatClient::userList() const{
    return m_users;
}

QVector<Message> ChatClient::messageList() const{
    return m_messages;
}

void ChatClient::userListClear(){
    m_users.clear();
}

void ChatClient::messageListClear(){
    m_messages.clear();
}

void ChatClient::setCurrentUser(){
    m_currentUser = getUserByLogin(m_currentUserLogin);
}

void ChatClient::loginResponse(){
    if (net->getMsg().split("$$")[1] == "true")
        m_currentUserLogin = net->getMsg().split("$$")[2];
}

void ChatClient::regResponse(){
    if (net->getMsg().split("$$")[1] == "success")
        m_currentUserLogin = net->getMsg().split("$$")[2];
}

void ChatClient::addMessage(QString msg){
    msg.replace("$$", " ");
    QString code = QString::number(RequestAPI::AddMessage);
    QString from = QString::number(getUserByLogin(m_currentUserLogin)->getUserId());
    QString to = m_userForChat?QString::number(m_userForChat->getUserId()):"0";
    QString netStr = code + "$$" + msg + "$$" + from + "$$" + to;
    net->sendMsg(netStr);
}
