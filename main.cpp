#include "mainwindow.h"
#include <loginDialog.h>
#include <QApplication>
#include <QMap>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;

    QMap<QString,QString> users;
    users.insert("gegham","gegham2002");
    LoginDialog* loginDialog = new LoginDialog(users,&w);
    loginDialog->resize(300,400);
    loginDialog->show();
    return a.exec();
}
