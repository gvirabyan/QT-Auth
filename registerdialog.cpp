#include "registerdialog.h"
#include <QMessageBox>
#include <iostream>


RegisterDialog::RegisterDialog(QMap<QString,QString>& map,QWidget* parent)
    : QDialog(parent),users(map)
{
    login = new QLineEdit(this);
    password = new QLineEdit(this);
    submit = new QPushButton("submit",this);

    validator = new QRegularExpressionValidator(QRegularExpression("[A-Za-z0-9]{3,15}"), this);
    login->setValidator(validator);
    password->setValidator(validator);

    login->setPlaceholderText("login");
    password->setPlaceholderText("password");

    QVBoxLayout* vly = new QVBoxLayout(this);

    vly->addWidget(login);
    vly->addWidget(password);
    vly->addWidget(submit);

    QObject::connect(submit,&QPushButton::clicked,this,&RegisterDialog::onRegisterClick);

    QObject::connect(login, &QLineEdit::textChanged, this, [this](){ validateInput(login); });
    QObject::connect(password, &QLineEdit::textChanged, this, [this](){ validateInput(password); });

}

void RegisterDialog::onRegisterClick()
{
    if(RegisterDialog::users.contains(login->text()))
    {
        QMessageBox::critical(this,"","User already exits! ");
    }
    else {
        users.insert(login->text(),password->text());
        QMessageBox::information(this,"","Register success!");

    }
    for (auto it = RegisterDialog::users.begin(); it != RegisterDialog::users.end(); ++it) {
        std::cout << it.key().toStdString() << " "
                  << it.value().toStdString() << std::endl;
    }
}
void RegisterDialog::validateInput(QLineEdit* field)
{
    int pos = 0;
    QString text = field->text();
    if (validator->validate(text,pos) != QValidator::Acceptable) {
        field->setStyleSheet("QLineEdit { border: 2px solid red; }");
    } else {
        field->setStyleSheet("QLineEdit { border: 2px solid green; }");
    }
}
