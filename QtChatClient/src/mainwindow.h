#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QPointer>
#include <QMainWindow>
#include <qlabel.h>
#include <qlistwidget.h>
#include "net.h"
#include "chatclient.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(NetClient* net_ptr, ChatClient* chat_ptr, QWidget *parent = nullptr);
    ~MainWindow();
    static MainWindow* createClient();
    void selectMessageForList(int idx);
signals:
    void initialized();
    void sendMessage(QString msg);
public slots:
    void userUpdate(std::shared_ptr<User> user);
    void userListUpdate();
    void messageListUpdate(Message message);
private slots:
    void init();
    void on_actionExit_triggered();
    void on_sendMessage_clicked();
    void on_messageEdit_returnPressed();
    void on_actionGetUserList_triggered();
    void on_actionGetMessageList_triggered();
    void on_userList_itemClicked(QListWidgetItem *item);
private:
    Ui::MainWindow *ui;
    QPointer<NetClient> net;
    QPointer<ChatClient> chat;
    int m_userForChatId;
    void loadData();
};
#endif // MAINWINDOW_H
