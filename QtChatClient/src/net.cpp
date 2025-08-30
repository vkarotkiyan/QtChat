#include "config.h"
#include "net.h"

NetClient::NetClient(QObject *parent) : QObject{parent} {
    Config conf = Config();
    QVector<QString> confV = conf.readConfig();
    socket = new QTcpSocket(this);
    socket->connectToHost(confV[0], confV[1].toInt());
    connect(socket, &QTcpSocket::readyRead, this, &NetClient::slotReadyRead);
    connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);
}

NetClient::~NetClient(){
    delete socket;
}

void NetClient::sendMsg(const QString& str){
    Data.clear();
    QDataStream out(&Data, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_6_9);
    out << qint16(0) << str;
    out.device()->seek(0);
    out << qint16(Data.size() - sizeof(qint16));
    socket->write(Data);
}

const QString& NetClient::getMsg() const{
    return m_netStrList;
}

void NetClient::slotReadyRead(){
    QDataStream in(socket);
    nextBlockSize = 0;
    in.setVersion(QDataStream::Qt_6_9);
    if (in.status() == QDataStream::Ok){
        for (;;){
            if(nextBlockSize == 0){
                if(socket->bytesAvailable() < 2){
                    break;
                }
                in >> nextBlockSize;
            }
            if(socket->bytesAvailable() < nextBlockSize){
                break;
            }
            in >> m_netStrList;
            serverHandler(m_netStrList.split("$$")[0].toInt());
            //qDebug() << m_netStrList;
            nextBlockSize = 0;
        }
    } else {
        QMessageBox::critical(nullptr, tr("Error"), tr("Error receive data"));
    }
}

void NetClient::serverHandler(int msgType){
    switch (msgType) {
    case RequestAPI::UserList:
        emit userListResponse();
        break;
    case RequestAPI::MessageList:
        emit messageListResponse();
        break;
    case RequestAPI::Registration:
        emit regResponse();
        break;
    case RequestAPI::Login:
        emit loginResponse();
        break;
    case RequestAPI::AddMessage:
        emit messageResponse();
        break;
    case RequestAPI::UserListUpdate:
        emit userListUpdate();
        break;
    default:
        break;
    }
}
