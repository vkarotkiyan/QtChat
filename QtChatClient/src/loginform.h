#ifndef LOGINFORM_H
#define LOGINFORM_H

//#include "chatclient.h"
#include <QPointer>
#include <QWidget>

namespace Ui {
class loginForm;
}

class loginForm : public QWidget
{
    Q_OBJECT
public:
    explicit loginForm(QWidget *parent = nullptr);
    ~loginForm();
    //void setChat(QPointer<ChatClient> chat_ptr);
signals:
    void registrationRequested();
    void accepted();
    void rejected();
    void loginRequest(QString login, QString password);
private slots:
    void on_registrationButton_clicked();
    void on_buttonBox_accepted();
    void on_buttonBox_rejected();
private:
    Ui::loginForm *ui;
    //QPointer<ChatClient> chat;
};

#endif // LOGINFORM_H
