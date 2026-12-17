#include "mainwindow.h"
#include "logger.h"
#include <QApplication>
#include <QCoreApplication>
int main(int argc,char *argv[]){QApplication app(argc,argv);QCoreApplication::setOrganizationName("QtLabs");QCoreApplication::setApplicationName("Diagnostics");AppLogger::install();qInfo()<<"Приложение запущено";MainWindow w;w.show();return app.exec();}
