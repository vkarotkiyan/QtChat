#include "database.h"
#include "config.h"

void Database::connection(){
    Config conf = Config();
    QVector<QString> confV = conf.readConfig();
    m_db_name = confV[4];
    m_db = QSqlDatabase::addDatabase("QMYSQL");
    m_db.setHostName(confV[2]);
    m_db.setPort(confV[3].toInt());
    m_db.setUserName(confV[5]);
    m_db.setPassword(confV[6]);
    if(!m_db.open()){
        emit wrLog(curDateTime() + " " + m_db.lastError().text());
        return;
    }
    else {
        emit wrLog(curDateTime() + " Connection to db is established");
    }
    initdb();
}

bool Database::sendRequest(const QString &request){
    if (m_db.open()) {
        QSqlQuery query(m_db); // database()
        if(!query.exec(request)){
            emit wrLog(curDateTime() + " " + query.lastError().text());
            return false;
        }
        emit wrLog(curDateTime() + " Request \'" + request.left(16) + "...\' completed");
        return true;
    } else
        return false;
}

QVector<QString> Database::getRequest(const QString &request, int &num_rows, int &num_fields){
    QVector<QString> result;
    m_query = request;
    QSqlQuery query(m_db); // database()
    if (query.exec(m_query)) {
        while (query.next())
            for (int i = 0; i<query.record().count(); i++)
                result.push_back(query.record().field(i).value().toString());
    }
    else
        emit wrLog(curDateTime() + " " + query.lastError().text());
    num_rows = query.numRowsAffected();
    num_fields = query.record().count();
    emit wrLog(curDateTime() + " Request \'" + request.left(16) + "...\' completed");
    m_query.clear();
    return result;
}

QSqlDatabase Database::database(){
    return m_db;
}

void Database::initdb(){
    m_query = "CREATE DATABASE IF NOT EXISTS " + m_db_name;
    sendRequest(m_query);

    m_db.setDatabaseName(m_db_name);

    m_query = "USE " + m_db_name;
    sendRequest(m_query);
    m_query = "CREATE TABLE IF NOT EXISTS users ("
              "id SERIAL PRIMARY KEY,"
              "login VARCHAR(50) NOT NULL UNIQUE,"
              "password char(10) NOT NULL DEFAULT '0',"
              "name VARCHAR(100) NOT NULL,"
              "status TINYINT NOT NULL DEFAULT 0 CHECK(status IN(0, -1, 1)),"
              "socket_descriptor INTEGER UNSIGNED NOT NULL DEFAULT 0"
              ")";
    sendRequest(m_query);
    m_query = "CREATE TABLE IF NOT EXISTS messages ("
              "id SERIAL PRIMARY KEY,"
              "msg_text TEXT NOT NULL,"
              "msg_from INTEGER NOT NULL REFERENCES users(id),"
              "msg_to INTEGER NOT NULL DEFAULT 0,"
              "msg_status TINYINT NOT NULL DEFAULT 0 CHECK(msg_status IN(0, 1, 2)),"
              "msg_timestamp INTEGER UNSIGNED NOT NULL DEFAULT 0"
              ")";
    sendRequest(m_query);
    m_query = "CREATE TABLE IF NOT EXISTS pwdhashes ("
              "user_id INTEGER NOT NULL REFERENCES users(id),"
              "pwdhash VARCHAR(10) NOT NULL"
              ")";
    sendRequest(m_query);

    m_query = "UPDATE users SET socket_descriptor = 0 WHERE socket_descriptor > 0;";
    sendRequest(m_query);
    m_query.clear();
}
