#ifndef NETSERVER_H
#define NETSERVER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QTime>
#include <QStringList>
#include<QPointer>

enum RequestAPI {
    UserList,
    MessageList,
    Registration,
    Login,
    AddMessage,
    UserListUpdate
};

class NetServer : public QTcpServer
{
    Q_OBJECT
public:
    NetServer();
    void start();
    QString getPortNumber();
    QTcpSocket *socket;
    void sendMsgToAll(const QString& str);
    void sendMsg(const QString& str, QTcpSocket* socket);
    void sendMsgTo(const QString& str, qintptr socketDescriptor);
    const QString& getMsg() const;
    QVector<QTcpSocket*> getSockets();
signals:
    void wrLog(const QString& logStr);
    void login(QTcpSocket* socket);
    void signUp(QTcpSocket* socket);
    void sendUsersList(QTcpSocket* socket);
    void sendMessagesList(QTcpSocket* socket);
    void addMessage(QTcpSocket* socket);
    void clientDisconnected();
public slots:
    void incomingConnection(qintptr socketDescriptor);
    void closeClientConnection();
    void disconnectClient(qintptr socketDescriptor);
    void slotReadyRead();
private slots:
    void clientHandler(int msgType);
private:
    int m_port;
    QVector<QTcpSocket*> Sockets;
    QByteArray Data;
    qint16 nextBlockSize;
    QString m_netStrList;
};

#endif // NETSERVER_H
