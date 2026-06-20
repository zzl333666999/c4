#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include "store.h"

QT_BEGIN_NAMESPACE
class QLineEdit;
class QPushButton;
QT_END_NAMESPACE

class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LoginDialog(AuthManager &auth, QWidget *parent = nullptr);
    User* getLoggedInUser() const { return loggedUser; }

private slots:
    void onLoginClicked();
    void onRegisterClicked();

private:
    AuthManager &authManager;
    User* loggedUser;

    QLineEdit *phoneEdit;
    QLineEdit *passwordEdit;
    QPushButton *loginButton;
    QPushButton *registerButton;
};

#endif // LOGINDIALOG_H