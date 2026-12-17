#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QWidget>
class QLineEdit;class QTextEdit;class QLabel;
class MainWindow:public QWidget{Q_OBJECT
public:explicit MainWindow(QWidget *parent=nullptr);
private slots:void validateAndSave();void testAssertions();void clearForm();
private:QLineEdit *m_name=nullptr,*m_code=nullptr;QLineEdit *m_age=nullptr;QLineEdit *m_amount=nullptr;QTextEdit *m_log=nullptr;QLabel *m_status=nullptr;void append(const QString &);
};
#endif
