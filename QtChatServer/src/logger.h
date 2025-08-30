#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include "config.h"

class Logger : public QObject
{
    Q_OBJECT
public:
    explicit Logger(QObject *parent = nullptr){};
    ~Logger() = default;
    void writeLog(QString str); // Записываем строку в log-файл
    //void readLog(); // Читаем log-файл в переменную m_log
signals:
    void showLog(const QString& logStr);
private:
    QString log_file;
    QVector<QString> m_log;
};

#endif // LOGGER_H
