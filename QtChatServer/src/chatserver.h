#ifndef CHATSERVER_H
#define CHATSERVER_H

#include "netserver.h"
#include "database.h"
#include "logger.h"
#include "user.h"
#include "message.h"
#include <QObject>
#include <QPointer>
#include <QTimer>

class ChatServer : public QObject
{
    Q_OBJECT
public:
    explicit ChatServer(NetServer* net_ptr, Database* db_ptr, QObject *parent = nullptr);
    void getUsersList(); // Получение списка пользователей из базы и загрузка в память
    void getMessagesList();
    std::shared_ptr<User> getUserById(const int&) const;
    std::shared_ptr<User> getUserByLogin(const QString&) const;
    std::shared_ptr<User> getUserByName(const QString&) const;
    std::shared_ptr<User> getUserBySd(const int&) const;
public slots:
    void sendUsersList(QTcpSocket *socket); // Отправка списка пользователей клиенту
    void sendMessagesList(QTcpSocket *socket);
    void login(QTcpSocket* socket); // Аутентификация пользователя
    void signUp(QTcpSocket* socket); // Регистрация пользователя
    void addMessage(QTcpSocket* socket);
    void clientDisconnected();
    void disconnectClient(qintptr socketDescriptor);
signals:
    void initialized();
    void wrLog(const QString& logStr);
    void usersViewUpdate();
    void messagesViewUpdate();
private slots:
    void init();
private:
    QPointer<NetServer> net;
    QPointer<Database> db;
    QPointer<Logger> log;
    QVector<std::shared_ptr<User>> m_users; // Массив пользователей
    QVector<Message> m_messages; // Массив сообщений
    std::shared_ptr<User> m_currentUser = nullptr; // Активный пользователь
    //std::shared_ptr<User> m_userForChat = nullptr; // Пользователь, с которым ведется общение
};

#endif // CHATSERVER_H
