#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H
#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QRegularExpressionValidator>

class RegisterDialog : public QDialog
{
public:
    RegisterDialog(QMap<QString,QString>& map,QWidget* parent = nullptr);

private:
    QLineEdit* login;
    QLineEdit* password;
    QPushButton* submit;
    QMap<QString,QString>& users;
    QRegularExpressionValidator* validator;


public slots:
    void onRegisterClick();
    void validateInput(QLineEdit* field);

};

#endif // REGISTERDIALOG_H
