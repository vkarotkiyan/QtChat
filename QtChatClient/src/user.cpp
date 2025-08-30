#include "user.h"

User::User(const int& id, const QString& login, const QString& password,
           const QString& name, const int& status, const int& sd) :
    m_id(id), m_login(login), m_password(password), m_name(name), m_status(status), m_socketDescriptor(sd) {
}

void User::setUserPassword(const QString& password) {
    m_password = password;
}

void User::setUserName(const QString& name) {
    m_name = name;
}

void User::setSocketDescriptor(const int &socketDescriptor){
    m_socketDescriptor = socketDescriptor;
}

const int& User::getUserId() const {
    return m_id;
}

const QString& User::getUserLogin() const {
    return m_login;
}

const QString& User::getUserPassword() {
    return m_password;
}

const QString& User::getUserName() const {
    return m_name;
}

const int& User::getUserStatus() const {
    return m_status;
}

const int &User::getSocketDescriptor() const{
    return m_socketDescriptor;
}

