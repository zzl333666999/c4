#include "registerdialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QMessageBox>

RegisterDialog::RegisterDialog(AuthManager &auth, QWidget *parent)
    : QDialog(parent), authManager(auth)
{
    setWindowTitle("用户注册");
    setFixedSize(350, 250);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QFormLayout *formLayout = new QFormLayout;

    phoneEdit = new QLineEdit;
    idCardEdit = new QLineEdit;
    userNameEdit = new QLineEdit;
    passwordEdit = new QLineEdit;
    passwordEdit->setEchoMode(QLineEdit::Password);
    addressCombo = new QComboBox;
    addressCombo->addItem("德智", static_cast<int>(AddressName::DEZHI));
    addressCombo->addItem("天马", static_cast<int>(AddressName::TIANMA));
    addressCombo->addItem("中心", static_cast<int>(AddressName::CENTER));
    addressCombo->addItem("综合", static_cast<int>(AddressName::ZONGHE));
    addressCombo->addItem("东方红", static_cast<int>(AddressName::DONGFANGHONG));

    formLayout->addRow("手机号:", phoneEdit);
    formLayout->addRow("身份证:", idCardEdit);
    formLayout->addRow("用户名:", userNameEdit);
    formLayout->addRow("密码:", passwordEdit);
    formLayout->addRow("默认地址:", addressCombo);
    mainLayout->addLayout(formLayout);

    registerBtn = new QPushButton("注册");
    mainLayout->addWidget(registerBtn);

    connect(registerBtn, &QPushButton::clicked, this, &RegisterDialog::onRegisterClicked);
}

void RegisterDialog::onRegisterClicked()
{
    QString phone = phoneEdit->text().trimmed();
    QString idcard = idCardEdit->text().trimmed();
    QString name = userNameEdit->text().trimmed();
    QString password = passwordEdit->text().trimmed();
    AddressName addr = static_cast<AddressName>(addressCombo->currentData().toInt());

    if (phone.isEmpty() || idcard.isEmpty() || name.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请填写所有字段");
        return;
    }

    bool success = authManager.registerUser(phone.toStdString(), idcard.toStdString(),
                                            name.toStdString(), password.toStdString(), addr);
    if (success) {
        registeredPhone = phone.toStdString();
        accept();
    } else {
        QMessageBox::critical(this, "注册失败", "该手机号已注册");
    }
}