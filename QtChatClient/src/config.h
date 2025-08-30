#ifndef CONFIG_H
#define CONFIG_H
#include <QFile>
#include <QTextStream>
#include <QString>
#include <QVector>
#include <QDateTime>

QString curDateTime();
QString showDateTimeFromSecs(long long t);

class Config
{
public:
    Config() = default;
    ~Config() = default;
    void writeConfig(); // Сохранение конфига
    QVector<QString> readConfig(); // Чтение конфига
    QString readConfigValue(QString value);
private:
    QString pathFile(QString file); // Вычисление домашнего каталога + имя файла
};

#endif // CONFIG_H
