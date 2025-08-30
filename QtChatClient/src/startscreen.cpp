#include "startscreen.h"
#include "ui_startscreen.h"
#include "sha1.h"

StartScreen::StartScreen(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::StartScreen)
    , net(new NetClient)
    , chat(new ChatClient(net))
{
    ui->setupUi(this);

    connect(ui->loginWidget, &loginForm::registrationRequested, this, &StartScreen::setRegistrationForm);
    connect(ui->loginWidget, &loginForm::loginRequest, this, &StartScreen::login);
    connect(net, &NetClient::loginResponse, this, &StartScreen::loginResponse);
    connect(ui->loginWidget, &loginForm::rejected, this, &StartScreen::onRejectRequested);
    connect(net, &NetClient::loginResponse, chat, &ChatClient::loginResponse);

    connect(ui->registrationWidget, &registrationForm::loginRequested, this, &StartScreen::setLoginForm);
    connect(ui->registrationWidget, &registrationForm::regRequest, this, &StartScreen::reg);
    connect(net, &NetClient::regResponse, this, &StartScreen::regResponse);
    connect(ui->registrationWidget, &registrationForm::rejected, this, &StartScreen::onRejectRequested);
    connect(net, &NetClient::regResponse, chat, &ChatClient::regResponse);
}

StartScreen::~StartScreen(){
    delete ui;
}

QPointer<NetClient> StartScreen::getNet(){
    return net;
}

QPointer<ChatClient> StartScreen::getChat(){
    return chat;
}

void StartScreen::setLoginForm(){
    ui->stackedWidget->setCurrentIndex(0);
}

void StartScreen::setRegistrationForm(){
    ui->stackedWidget->setCurrentIndex(1);
}

void StartScreen::login(QString login, QString password){
    m_userLogin = login;
    QString code = QString::number(RequestAPI::Login);
    QString passHash = QString::number(*sha1(password.toStdString().c_str(), password.toStdString().length()));
    QString netStr = code + "$$" + login + "$$" + passHash;
    net->sendMsg(netStr);
}

void StartScreen::loginResponse(){
    if (net->getMsg().split("$$")[1] == "true"){
        onLoggedIn();
    } else if (net->getMsg().split("$$")[1] == "blocked") {
        QMessageBox::critical(this, tr("Error"), tr("Login is blocked by admin"));
        return;
    } else {
        QMessageBox::critical(this, tr("Error"), tr("Login or password is wrong"));
        return;
    }
}

void StartScreen::reg(QString login, QString password, QString name){
    m_userLogin = login;
    QString code = QString::number(RequestAPI::Registration);
    QString passHash = QString::number(*sha1(password.toStdString().c_str(), password.toStdString().length()));
    QString netStr = code + "$$" + login + "$$" + passHash + "$$" + name;
    net->sendMsg(netStr);
}

void StartScreen::regResponse(){
    if (net->getMsg().split("$$")[1] == "success"){
        onLoggedIn();
    } else if (net->getMsg().split("$$")[1] == "exist"){
        QMessageBox::critical(this, tr("Error"), tr("Login is already registered"));
    } else {
        QMessageBox::critical(this, tr("Error"), tr("Login or password is ***"));
        return;
    }
}

void StartScreen::onLoggedIn(){
    accept();
}

void StartScreen::onRejectRequested(){
    reject();
}
