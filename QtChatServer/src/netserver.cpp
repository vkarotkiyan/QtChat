#include "netserver.h"
#include "config.h"

NetServer::NetServer() {
    Config conf = Config();
    conf.readConfig();
    m_port = conf.readConfigValue("server_port").toInt();
    nextBlockSize = 0;
}

void NetServer::start(){
    if (this->listen(QHostAddress::Any, m_port)){
        emit wrLog(curDateTime() + " Server listening port " + QString::number(m_port));
    } else {
        emit wrLog(curDateTime() + " Network initialization error");
    }
}

QString NetServer::getPortNumber(){
    return QString::number(m_port);
}

void NetServer::incomingConnection(qintptr socketDescriptor){
    socket = new QTcpSocket;
    socket->setSocketDescriptor(socketDescriptor);
    connect(socket, &QTcpSocket::readyRead, this, &NetServer::slotReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &NetServer::closeClientConnection);
    Sockets.push_back(socket);
    emit wrLog(curDateTime() + " Client connected with descriptor " + QString::number(socketDescriptor));
}

void NetServer::closeClientConnection(){
    auto client = qobject_cast<QTcpSocket*>(sender());
    Sockets.removeOne(client);
    emit wrLog(curDateTime() + " Client disconnected");
    emit clientDisconnected();
}

void NetServer::disconnectClient(qintptr socketDescriptor){
    for (int i = 0; i < Sockets.size(); ++i) {
        if (Sockets[i]->socketDescriptor() == socketDescriptor) {
            disconnect(Sockets[i], &QTcpSocket::readyRead, this, &NetServer::slotReadyRead);
            disconnect(Sockets[i], &QTcpSocket::disconnected, this, &NetServer::closeClientConnection);
            delete Sockets.takeAt(i);
            return;
        }
    }
}

void NetServer::slotReadyRead(){
    socket = (QTcpSocket*)sender();
    QDataStream in(socket);
    in.setVersion(QDataStream::Qt_6_9);
    if (in.status() == QDataStream::Ok){
        for (;;){
            if(nextBlockSize == 0){
                if(socket->bytesAvailable() < 2){
                    emit wrLog(curDateTime() + " Data < 2, break");
                    break;
                }
                in >> nextBlockSize;
            }
            if(socket->bytesAvailable() < nextBlockSize){
                emit wrLog(curDateTime() + " Data not full, break");
                break;
            }
            QString str;
            in >> str;
            m_netStrList = str;
            emit wrLog(curDateTime() + " Get message: " + str);
            clientHandler(m_netStrList.split("$$")[0].toInt());
            nextBlockSize = 0;
            break;
        }
    } else {
        emit wrLog(curDateTime() + " DataStream error");
    }
}

void NetServer::clientHandler(int codeMsg){
    switch (codeMsg) {
    case RequestAPI::UserList:
        emit sendUsersList(socket);
        break;
    case RequestAPI::MessageList:
        emit sendMessagesList(socket);
        break;
    case RequestAPI::Registration:
        emit signUp(socket);
        break;
    case RequestAPI::Login:
        emit login(socket);
        break;
    case RequestAPI::AddMessage:
        emit addMessage(socket);
        break;
    case RequestAPI::UserListUpdate:
        //emit userListUpdate();
        break;
    default:
        break;
    }
}

void NetServer::sendMsgToAll(const QString& str){
    Data.clear();
    QDataStream out(&Data, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_6_9);
    out << qint16(0) << str;
    out.device()->seek(0);
    out << qint16(Data.size() - sizeof(qint16));
    for (int i = 0; i < Sockets.size(); i++){
        Sockets[i]->write(Data);
    }
    emit wrLog(curDateTime() + " Send message: " + str);
}

void NetServer::sendMsg(const QString& str, QTcpSocket *socket){
    Data.clear();
    QDataStream out(&Data, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_6_9);
    out << qint16(0) << str;
    out.device()->seek(0);
    out << qint16(Data.size() - sizeof(qint16));
    socket->write(Data);
    emit wrLog(curDateTime() + " Send message: " + str + " to client with descriptor " +
               QString::number(socket->socketDescriptor()));
}

void NetServer::sendMsgTo(const QString &str, qintptr socketDescriptor){
    Data.clear();
    QDataStream out(&Data, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_6_9);
    out << qint16(0) << str;
    out.device()->seek(0);
    out << qint16(Data.size() - sizeof(qint16));
    for (int i = 0; i < Sockets.size(); i++)
        if (Sockets[i]->socketDescriptor() == socketDescriptor){
            Sockets[i]->write(Data);
            emit wrLog(curDateTime() + " Send message: " + str + " to client with descriptor " +
                                QString::number(Sockets[i]->socketDescriptor()));
        }
}

const QString& NetServer::getMsg() const {
    return m_netStrList;
}

QVector<QTcpSocket *> NetServer::getSockets(){
    return Sockets;
}
