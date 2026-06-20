#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>
#include "store.h"

QT_BEGIN_NAMESPACE
class QLineEdit;
class QComboBox;
class QPushButton;
QT_END_NAMESPACE

class RegisterDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RegisterDialog(AuthManager &auth, QWidget *parent = nullptr);
    std::string getRegisteredPhone() const { return registeredPhone; }

private slots:
    void onRegisterClicked();

private:
    AuthManager &authManager;
    std::string registeredPhone;

    QLineEdit *phoneEdit;
    QLineEdit *idCardEdit;
    QLineEdit *userNameEdit;
    QLineEdit *passwordEdit;
    QComboBox *addressCombo;
    QPushButton *registerBtn;
};

#endif // REGISTERDIALOG_H