#include "loginDialog.h"
#include <QVBoxLayout>
#include <iostream>
#include <QLabel>
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

#include "registerdialog.h"

LoginDialog::LoginDialog(QMap<QString,QString>& map,QWidget* parent )
    : QDialog(parent),users(map)
{
    logo = new QLabel(this);
    login = new QLineEdit(this);
    password = new QLineEdit(this);
    submit = new QPushButton("Submit",this);

    logo->setPixmap(QPixmap(":/images/logo").scaled(100, 100));
    logo->setFixedSize(100, 200);

    validator = new QRegularExpressionValidator(QRegularExpression("[A-Za-z0-9]{3,15}"), this);
    login->setValidator(validator);
    password->setValidator(validator);

    login->setPlaceholderText("login");
    password->setPlaceholderText("password");

    QVBoxLayout* ly = new QVBoxLayout(this);
    QHBoxLayout* hly = new QHBoxLayout(this);

    QLabel* suggestRegister = new QLabel("Are you not registered yet? ",this);

    openRegDialogBtn = new QPushButton("Register",this);

    hly->addWidget(suggestRegister);
    hly->addWidget(openRegDialogBtn);

    ly->addWidget(logo, 0, Qt::AlignHCenter);
    ly->addWidget(login);
    ly->addWidget(password);
    ly->addWidget(submit);

    ly->addLayout(hly);

    QObject::connect(login, &QLineEdit::textChanged, this, [this](){ validateInput(login); });
    QObject::connect(password, &QLineEdit::textChanged, this, [this](){ validateInput(password); });

    QObject::connect(openRegDialogBtn,&QPushButton::clicked,this,&LoginDialog::onRegisterClick);
    QObject::connect(submit,&QPushButton::clicked,this,&LoginDialog::onSubmitClick);
}

LoginDialog::~LoginDialog(){}

void LoginDialog::onSubmitClick()
{
    if(LoginDialog::users.contains(login->text()) && users.value(login->text()) == password->text())
    {
        QMessageBox::information(this,"Login","Success");
    }
    else {
        QMessageBox::critical(this,"","Wrong login or password!");

    }

}
void LoginDialog::onRegisterClick()
{
    RegisterDialog registerDialog(users,this);
    registerDialog.exec();
}

void LoginDialog::validateInput(QLineEdit* field)
{
    int pos = 0;
    QString text = field->text();
    if (validator->validate(text,pos) != QValidator::Acceptable) {
        field->setStyleSheet("QLineEdit { border: 2px solid red; }");
    } else {
        field->setStyleSheet("QLineEdit { border: 2px solid green; }");
    }
}
