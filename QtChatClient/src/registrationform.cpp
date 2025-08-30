#include "registrationform.h"
#include "ui_registrationform.h"
#include <QMessageBox>

registrationForm::registrationForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::registrationForm)
{
    ui->setupUi(this);
}

registrationForm::~registrationForm(){
    delete ui;
}

// void registrationForm::setChat(QPointer<ChatClient> chat_ptr){
//     chat = chat_ptr;
// }

void registrationForm::on_loginButton_clicked(){
    emit loginRequested();
}

void registrationForm::on_buttonBox_accepted(){
    if (ui->passwordEdit->text() == ui->passwordConfirmEdit->text()){
        emit regRequest(ui->loginEdit->text(), ui->passwordEdit->text(), ui->nameEdit->text());
    } else {
        QMessageBox::critical(this, tr("Error"), tr("Passwords not match"));
        return;
    }
}

void registrationForm::on_buttonBox_rejected(){
    emit rejected();
}
