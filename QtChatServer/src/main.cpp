#include "mainwindow.h"
#include <QApplication>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator myappTranslator;
    myappTranslator.load("translations/my_ru.qm");
    a.installTranslator(&myappTranslator);

    QTranslator defaultTranslator;
    defaultTranslator.load("translations/qt_ru.qm");
    a.installTranslator(&defaultTranslator);

    MainWindow w;
    w.show();
    return a.exec();
}
