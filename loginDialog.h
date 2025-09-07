#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QMap>
#include <QRegularExpressionValidator>
#include <QLabel>


class LoginDialog : public QDialog
{
public:
    LoginDialog(QMap<QString,QString>& map,QWidget* parent = nullptr);
    ~LoginDialog();

private:
    QLabel* logo;
    QLineEdit* login;
    QLineEdit* password;
    QPushButton* submit;
    QPushButton* openRegDialogBtn;
    QMap<QString,QString>& users;
    QRegularExpressionValidator* validator;

public slots:
    void onSubmitClick();
    void onRegisterClick();
    void validateInput(QLineEdit* field);

};

#endif // LOGINDIALOG_H
