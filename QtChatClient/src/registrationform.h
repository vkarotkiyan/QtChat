#ifndef REGISTRATIONFORM_H
#define REGISTRATIONFORM_H

//#include "chatclient.h"
#include <QPointer>
#include <QWidget>

namespace Ui {
class registrationForm;
}

class registrationForm : public QWidget
{
    Q_OBJECT
public:
    explicit registrationForm(QWidget *parent = nullptr);
    ~registrationForm();
    //void setChat(QPointer<ChatClient> chat_ptr);
signals:
    void loginRequested();
    void accepted();
    void rejected();
    void regRequest(QString login, QString password, QString mame);
private slots:
    void on_loginButton_clicked();
    void on_buttonBox_accepted();
    void on_buttonBox_rejected();
private:
    Ui::registrationForm *ui;
    //QPointer<ChatClient> chat;
};

#endif // REGISTRATIONFORM_H
