#include "logger.h"

void Logger::writeLog(QString str){
    Config conf = Config();
    conf.readConfig();
    log_file = conf.readConfigValue("log_file");
    QFile file(conf.pathFile(log_file));
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream logStream(&file);
        logStream << str + "\n";
        file.close();
    }
    emit showLog(str);
}
