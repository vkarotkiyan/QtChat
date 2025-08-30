#ifndef STARTSCREEN_H
#define STARTSCREEN_H

#include "net.h"
#include "chatclient.h"
#include <QPointer>
#include <QDialog>

namespace Ui {
class StartScreen;
}

class StartScreen : public QDialog
{
    Q_OBJECT
public:
    explicit StartScreen(QWidget *parent = nullptr);
    ~StartScreen();
    QString userLogin() const;
    QString userPassword() const;
    QPointer<NetClient> getNet();
    QPointer<ChatClient> getChat();
signals:
public slots:
    void setLoginForm();
    void setRegistrationForm();
    void login(QString login, QString password);
    void loginResponse();
    void reg(QString login, QString password, QString name);
    void regResponse();
    void onLoggedIn();
    void onRejectRequested();
private:
    Ui::StartScreen *ui;
    QPointer<NetClient> net;
    QPointer<ChatClient> chat;
    QString m_userLogin;
};

#endif // STARTSCREEN_H
