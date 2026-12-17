#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QWidget>
class QLineEdit;class QSpinBox;class QDoubleSpinBox;class QTextEdit;class QLabel;
class MainWindow:public QWidget{Q_OBJECT
public:explicit MainWindow(QWidget *parent=nullptr);
private slots:void validateAndSave();void testAssertions();void clearForm();
private:QLineEdit *m_name=nullptr,*m_code=nullptr;QSpinBox *m_age=nullptr;QDoubleSpinBox *m_amount=nullptr;QTextEdit *m_log=nullptr;QLabel *m_status=nullptr;void append(const QString &);
};
#endif
