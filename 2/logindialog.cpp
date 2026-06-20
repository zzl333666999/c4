#include "logindialog.h"
#include "registerdialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>

LoginDialog::LoginDialog(AuthManager &auth, QWidget *parent)
    : QDialog(parent), authManager(auth), loggedUser(nullptr)
{
    setWindowTitle("用户登录");
    setFixedSize(300, 150);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QFormLayout *formLayout = new QFormLayout;
    phoneEdit = new QLineEdit;
    passwordEdit = new QLineEdit;
    passwordEdit->setEchoMode(QLineEdit::Password);
    formLayout->addRow("手机号:", phoneEdit);
    formLayout->addRow("密码:", passwordEdit);
    mainLayout->addLayout(formLayout);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    loginButton = new QPushButton("登录");
    registerButton = new QPushButton("注册");
    btnLayout->addWidget(loginButton);
    btnLayout->addWidget(registerButton);
    mainLayout->addLayout(btnLayout);

    connect(loginButton, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    connect(registerButton, &QPushButton::clicked, this, &LoginDialog::onRegisterClicked);
}

void LoginDialog::onLoginClicked()
{
    QString phone = phoneEdit->text().trimmed();
    QString password = passwordEdit->text().trimmed();
    if (phone.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请填写完整信息");
        return;
    }

    User* user = authManager.loginUser(phone.toStdString(), password.toStdString());
    if (user) {
        loggedUser = user;
        accept();
    } else {
        QMessageBox::critical(this, "登录失败", "手机号或密码错误，或账户已冻结");
    }
}

void LoginDialog::onRegisterClicked()
{
    RegisterDialog reg(authManager, this);
    if (reg.exec() == QDialog::Accepted) {
        // 注册成功后，自动填充手机号
        phoneEdit->setText(QString::fromStdString(reg.getRegisteredPhone()));
        QMessageBox::information(this, "注册成功", "请使用新账号登录");
    }
}