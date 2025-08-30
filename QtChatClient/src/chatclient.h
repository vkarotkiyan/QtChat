#ifndef CHATCLIENT_H
#define CHATCLIENT_H

#include "net.h"
#include "user.h"
#include "message.h"
#include <QObject>
#include <QVector>
#include <QPointer>

class ChatClient : public QObject
{
    Q_OBJECT
public:
    explicit ChatClient(NetClient* net_ptr, QObject *parent = nullptr);
    void getUserList();
    std::shared_ptr<User> getUserById(const int&) const;
    std::shared_ptr<User> getUserByLogin(const QString&) const;
    std::shared_ptr<User> getUserByName(const QString&) const;
    std::shared_ptr<User> getCurrentUser() const;
    std::shared_ptr<User> getUserForChat() const;
    QVector<std::shared_ptr<User>> userList() const;
    QVector<Message> messageList() const;
    void userListClear();
    void messageListClear(); // Очиска массива сообщений
    void setCurrentUser();
    void setUserForChat(int userId); // Выбор пользователя для общения
signals:
    //void initialized();
    void userUpdate(std::shared_ptr<User> user);
    void messageListUpdate(Message message);
public slots:
    void loginResponse();
    void regResponse();
    void getMessageList();
    void addMessage(QString msg); // Отправка сообщения
    void userListResponse();
    void messageListResponse();
    void messageResponse();
private slots:
    //void init();
private:
    QVector<std::shared_ptr<User>> m_users; // Массив пользователей
    QVector<Message> m_messages; // Массив сообщений
    std::shared_ptr<User> m_currentUser = nullptr; // Активный пользователь
    std::shared_ptr<User> m_userForChat = nullptr; // Пользователь, с которым ведется общение
    NetClient* net;
    QString m_currentUserLogin;
};

#endif // CHATCLIENT_H
