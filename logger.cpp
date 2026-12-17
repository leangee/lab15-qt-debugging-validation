#include "logger.h"
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QStandardPaths>
#include <QMutex>
#include <QMutexLocker>
#include <QMessageLogContext>
#include <QTextStream>
#include <QDebug>
namespace {QMutex mutex;QFile *file=nullptr;
void handler(QtMsgType type,const QMessageLogContext &context,const QString &message){
 QMutexLocker lock(&mutex);if(!file||!file->isOpen())return;QString level;
 switch(type){case QtDebugMsg:level="DEBUG";break;case QtInfoMsg:level="INFO";break;case QtWarningMsg:level="WARNING";break;case QtCriticalMsg:level="CRITICAL";break;case QtFatalMsg:level="FATAL";break;}
 QTextStream out(file);out<<QDateTime::currentDateTime().toString(Qt::ISODateWithMs)<<" ["<<level<<"] "<<context.file<<":"<<context.line<<" "<<message<<"\n";out.flush();file->flush();
}}
namespace AppLogger {
QString logPath(){return QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).filePath("application.log");}
void install(){QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));file=new QFile(logPath());if(file->open(QIODevice::WriteOnly|QIODevice::Append|QIODevice::Text))qInstallMessageHandler(handler);else qWarning()<<"Не удалось открыть журнал:"<<file->errorString();}
}
