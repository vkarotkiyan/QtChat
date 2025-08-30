#include "config.h"

constexpr auto C_FILE = "chat_server_config.ini";

void Config::writeConfig(){
    QString ip = "127.0.0.1";
    QString port = "7777";
    QString mysql_server_ip = "localhost";
    QString mysql_server_port = "3306";
    QString mysql_database = "chatdb1";
    QString mysql_login = "root";
    QString mysql_password = "Victk0r$";
    QString db_interface = "mysqlapi";
    QString log_file = "chat_log.txt";
    QFile file(pathFile(C_FILE));
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream confValue(&file);
        confValue << ("server_ip = " + ip + "\n");
        confValue << ("server_port = " + port + "\n");
        confValue << "mysql_server_ip = " << mysql_server_ip << "\n";
        confValue << "mysql_server_port = " << mysql_server_port << "\n";
        confValue << "mysql_database = " << mysql_database << "\n";
        confValue << "mysql_login = " << mysql_login << "\n";
        confValue << "mysql_password = " << mysql_password << "\n";
        confValue << "db_interface = " << db_interface << "\n";
        confValue << "log_file = " << log_file << "\n";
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
            if (str.startsWith("mysql_server_ip"))
                config.push_back(str.remove(0, str.indexOf(delimiter) + 3));
            if (str.startsWith("mysql_server_port"))
                config.push_back(str.remove(0, str.indexOf(delimiter) + 3));
            if (str.startsWith("mysql_database"))
                config.push_back(str.remove(0, str.indexOf(delimiter) + 3));
            if (str.startsWith("mysql_login"))
                config.push_back(str.remove(0, str.indexOf(delimiter) + 3));
            if (str.startsWith("mysql_password"))
                config.push_back(str.remove(0, str.indexOf(delimiter) + 3));
            if (str.startsWith("db_interface"))
                config.push_back(str.remove(0, str.indexOf(delimiter) + 3));
            if (str.startsWith("log_file"))
                config.push_back(str.remove(0, str.indexOf(delimiter) + 3));
        }
        file.close();
    }
    else {
        config.push_back("127.0.0.1");
        config.push_back("7777");
        config.push_back("localhost");
        config.push_back("3306");
        config.push_back("chatdb1");
        config.push_back("root");
        config.push_back("Victk0r$");
        config.push_back("mysqlapi");
        config.push_back("chat_log.txt");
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

int findDiff(const QVector<int> &v1, const QVector<int> &v2){ // Ищем только что удаленный дескриптор сокета
    int result = 0;
    // XOR всех элементов первого вектора
    for(int num : v1) {
        result ^= num;
    }
    // XOR всех элементов второго вектора
    for(int num : v2) {
        result ^= num;
    }
    return result;
}
