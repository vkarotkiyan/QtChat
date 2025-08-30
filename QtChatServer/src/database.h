#ifndef DATABASE_H
#define DATABASE_H
#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QSqlField>

class Database : public QObject
{
    Q_OBJECT
public:
    Database() = default;
    void connection();
    bool sendRequest(const QString& request); // Запись данных в базу (INSERT, UPDATE)
    QVector<QString> getRequest(const QString& request, int& num_rows, int& num_fields); // Чтение данных из базы
    QSqlDatabase database();
private:
    void initdb();
    QSqlDatabase m_db;
    QString m_db_name;
    QString m_query;
signals:
    void wrLog(const QString& logStr);
};

#endif // DATABASE_H
