#include "mainwindow.h"
#include <QLineEdit>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QDoubleValidator>
#include <QLocale>
#include <QTextEdit>
#include <QLabel>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QRegularExpressionValidator>
#include <QRegularExpression>
#include <QIntValidator>
#include <QDoubleValidator>
#include <QLocale>
#include <QMessageBox>
#include <QDebug>
#include <QFileInfo>
MainWindow::MainWindow(QWidget *p):QWidget(p){
 setWindowTitle(QStringLiteral("Отладка и валидация Qt"));resize(720,560);auto *root=new QVBoxLayout(this);auto *form=new QFormLayout;
 m_name=new QLineEdit(this);m_name->setPlaceholderText("Имя контакта");m_name->setMaxLength(60);
 m_code=new QLineEdit(this);m_code->setPlaceholderText("Например, AB-1234");m_code->setValidator(new QRegularExpressionValidator(QRegularExpression("^[A-Z]{2}-[0-9]{4}$"),m_code));
 m_age=new QLineEdit(this);m_age->setValidator(new QIntValidator(1,120,m_age));m_age->setText("18");m_age->setPlaceholderText("1–120");
 m_amount=new QLineEdit(this);auto *amountValidator=new QDoubleValidator(0.01,1000000.0,2,m_amount);amountValidator->setNotation(QDoubleValidator::StandardNotation);amountValidator->setLocale(QLocale::c());m_amount->setValidator(amountValidator);m_amount->setText("1.00");m_amount->setPlaceholderText("Например, 125.50");
 form->addRow("Имя:",m_name);form->addRow("Код:",m_code);form->addRow("Возраст:",m_age);form->addRow("Сумма:",m_amount);root->addLayout(form);
 auto *buttons=new QHBoxLayout;auto *save=new QPushButton("Проверить и сохранить",this);auto *asserts=new QPushButton("Тест инвариантов",this);auto *clear=new QPushButton("Очистить",this);buttons->addWidget(save);buttons->addWidget(asserts);buttons->addWidget(clear);root->addLayout(buttons);
 m_status=new QLabel("Поля готовы к заполнению",this);root->addWidget(m_status);m_log=new QTextEdit(this);m_log->setReadOnly(true);root->addWidget(m_log,1);
 connect(save,&QPushButton::clicked,this,&MainWindow::validateAndSave);connect(asserts,&QPushButton::clicked,this,&MainWindow::testAssertions);connect(clear,&QPushButton::clicked,this,&MainWindow::clearForm);
 qInfo()<<"Окно диагностики создано";qDebug()<<"Путь журнала:"<<QFileInfo(AppLogger::logPath()).absoluteFilePath();
}
void MainWindow::append(const QString &s){m_log->append(s);}
void MainWindow::validateAndSave(){
 const QString name=m_name->text().trimmed(),code=m_code->text().trimmed();
 if(name.isEmpty()){qWarning()<<"Попытка сохранить пустое имя";m_status->setText("Имя обязательно");return;}
 if(m_code->hasAcceptableInput()==false){qWarning()<<"Некорректный код:"<<code;m_status->setText("Код должен иметь вид AB-1234");return;}
 bool ageOk=false;const int age=m_age->text().toInt(&ageOk);if(!ageOk||age<1||age>120){qWarning()<<"Возраст вне диапазона";m_status->setText("Возраст должен быть от 1 до 120");return;}
 bool ok=false;const double amount=QLocale::c().toDouble(m_amount->text(),&ok);
 if(!ok||amount<=0){qCritical()<<"Неверная сумма";m_status->setText("Сумма должна быть положительной");return;}
 qInfo().noquote()<<"Запись проверена:"<<name<<code<<"возраст"<<age<<"сумма"<<amount;
 append(QStringLiteral("Сохранено: %1 | %2 | %3 лет | %4").arg(name,code).arg(age).arg(amount,0,'f',2));m_status->setText("Проверка пройдена");
}
void MainWindow::testAssertions(){
 const int count=2;Q_ASSERT_X(count>=0,"testAssertions","Количество не может быть отрицательным");
 const QString sample="diagnostic";Q_ASSERT(!sample.isEmpty());qInfo()<<"Инварианты теста выполнены";append("Q_ASSERT и Q_ASSERT_X: условия выполнены. В Release assert отключается.");
}
void MainWindow::clearForm(){m_name->clear();m_code->clear();m_age->setText("18");m_amount->setText("1.00");qInfo()<<"Форма очищена";m_status->setText("Форма очищена");}
