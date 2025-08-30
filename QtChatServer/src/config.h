#ifndef CONFIG_H
#define CONFIG_H
#include <QFile>
#include <QTextStream>
#include <QString>
#include <QVector>
#include <QDateTime>

QString curDateTime();
QString showDateTimeFromSecs(long long t);
int findDiff(const QVector<int>& v1, const QVector<int>& v2);

class Config
{
public:
    Config() = default;
    ~Config() = default;
    void writeConfig(); // Сохранение конфига
    QVector<QString> readConfig(); // Чтение конфига
    QString readConfigValue(QString value);
    QString pathFile(QString file); // Вычисление домашнего каталога + имя файла
private:
};

#endif // CONFIG_H
