#ifndef USER_H
#define USER_H

#include <QString>

class User
{
public:
    User(const int&, const QString&, const QString&, const QString&, const int&, const int&);
    ~User() = default;
    void setUserPassword(const QString&);
    void setUserName(const QString&);
    void setSocketDescriptor(const int&);
    const int& getUserId() const;
    const QString& getUserLogin() const;
    const QString& getUserPassword();
    const QString& getUserName() const;
    const int& getUserStatus() const;
    const int& getSocketDescriptor() const;
private:
    int m_id = 0;
    QString m_login;
    QString m_password;
    QString m_name;
    int m_status = '0';
    int m_socketDescriptor = 0;
};

#endif // USER_H
