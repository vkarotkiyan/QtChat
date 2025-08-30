#include "config.h"

constexpr auto C_FILE = "chat_client_config.ini";

void Config::writeConfig(){
    QString ip = "127.0.0.1";
    QString port = "7777";
    QFile file(pathFile(C_FILE));
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream confValue(&file);
        confValue << ("server_ip = " + ip + "\n");
        confValue << ("server_port = " + port + "\n");
        file.close();
    }
}

QVector<QString> Config::readConfig(){
    QFile file(pathFile(C_FILE));
    QString str;
    QVector<QString> config;
    if (file.open(QIODevice::ReadOnly)) {
        const QString delimiter = " = ";
        QTextStream stream(&file);
        while (!stream.atEnd()) {
            str = stream.readLine();
            if (str.startsWith("server_ip"))
                config.push_back(str.remove(0, str.indexOf(delimiter) + 3));
            if (str.startsWith("server_port"))
                config.push_back(str.remove(0, str.indexOf(delimiter) + 3));
        }
        file.close();
    }
    else {
        config.push_back("127.0.0.1");
        config.push_back("7777");
        writeConfig();
    }
    return config;
}

QString Config::readConfigValue(QString value){
    const QString delimiter = " = ";
    QString str, confValue;
    QFile file(pathFile(C_FILE));
    if (file.open(QIODevice::ReadOnly)) {
        QTextStream stream(&file);
        while (!stream.atEnd()){
            str = stream.readLine();
            if (str.startsWith(value))
                confValue = str.remove(0, str.indexOf(delimiter) + 3);
        }
        file.close();
    }
    return confValue;
}

QString Config::pathFile(QString file){
#if defined(_WIN64) || defined(_WIN32)
    QString str1 = qgetenv("HOMEDRIVE");
    QString str2 = qgetenv("HOMEPATH");
    return str1 + str2 + "/" + file;
#elif defined(__linux__)
    return qgetenv("HOME") + "/" + file;
#endif
}

QString curDateTime() {
    return QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm:ss");
}

QString showDateTimeFromSecs(long long t){
    return QDateTime::fromSecsSinceEpoch(t).toString("dd.MM.yyyy HH:mm:ss");
}
