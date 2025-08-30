#include "loginform.h"
#include "ui_loginform.h"
#include <QMessageBox>

loginForm::loginForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::loginForm)
{
    ui->setupUi(this);
}

loginForm::~loginForm(){
    delete ui;
}

// void loginForm::setChat(QPointer<ChatClient> chat_ptr){
//     chat = chat_ptr;
// }

void loginForm::on_registrationButton_clicked(){
    emit registrationRequested();
}

void loginForm::on_buttonBox_accepted(){
    emit loginRequest(ui->loginEdit->text(), ui->passwordEdit->text());
}

void loginForm::on_buttonBox_rejected(){
    emit rejected();
}
