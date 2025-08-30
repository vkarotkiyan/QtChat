#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QPointer>
#include <QMainWindow>
#include <QSortFilterProxyModel>
#include "logger.h"
#include "netserver.h"
#include "database.h"
#include "chatserver.h"
#include "tablemodel.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
public slots:
    void showLog(const QString& logStr);
    void usersViewUpdate();
    void messagesViewUpdate();
private:
    Ui::MainWindow *ui;
    QPointer<NetServer> net;
    QPointer<Database> db;
    TableModel_U *model_u;
    TableModel_M *model_m;
    QSortFilterProxyModel *proxyModel_M;
    QString m_query;
    QPointer<Logger> log;
    QPointer<ChatServer> chats;
signals:
    void wrLog(const QString& logStr);
private slots:
    void on_actionExit_triggered();
    void onCellDoubleClicked(const QModelIndex &index);
};
#endif // MAINWINDOW_H
