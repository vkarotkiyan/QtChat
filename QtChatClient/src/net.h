#ifndef NET_H
#define NET_H

#include <QObject>
#include <QTcpSocket>
#include <QMessageBox>
#include <QTime>

enum RequestAPI {
    UserList,
    MessageList,
    Registration,
    Login,
    AddMessage,
    UserListUpdate
};

class NetClient : public QObject
{
    Q_OBJECT
public:
    explicit NetClient(QObject *parent = nullptr);
    ~NetClient();
    void sendMsg(const QString& str);
    const QString& getMsg() const;
    QTcpSocket *socket;
signals:
    void loginResponse();
    void regResponse();
    void userListResponse();
    void messageListResponse();
    void messageResponse();
    void userListUpdate();
public slots:
    void slotReadyRead();
private slots:
    void serverHandler(int type);
private:
    QByteArray Data;
    qint16 nextBlockSize;
    QString m_netStrList;
    QString m_ip;
    int m_port;
};

#endif // NET_H
