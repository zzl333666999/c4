#include "orderdialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QPushButton>

OrderDialog::OrderDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("创建订单");
    setFixedSize(300, 200);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QFormLayout *formLayout = new QFormLayout;

    typeCombo = new QComboBox;
    typeCombo->addItem("普通", static_cast<int>(GoodType::NORMAL));
    typeCombo->addItem("生鲜", static_cast<int>(GoodType::FRESH));
    typeCombo->addItem("药品", static_cast<int>(GoodType::MEDICINE));
    typeCombo->addItem("贵重", static_cast<int>(GoodType::VALUABLE));

    weightSpin = new QDoubleSpinBox;
    weightSpin->setRange(0.1, 100.0);
    weightSpin->setSingleStep(0.5);

    reserveSpin = new QSpinBox;
    reserveSpin->setRange(0, 7);
    reserveSpin->setSuffix(" 天");

    formLayout->addRow("商品类型:", typeCombo);
    formLayout->addRow("重量 (kg):", weightSpin);
    formLayout->addRow("预约天数:", reserveSpin);
    mainLayout->addLayout(formLayout);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    okButton = new QPushButton("确定");
    cancelButton = new QPushButton("取消");
    btnLayout->addWidget(okButton);
    btnLayout->addWidget(cancelButton);
    mainLayout->addLayout(btnLayout);

    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

GoodType OrderDialog::getGoodType() const
{
    return static_cast<GoodType>(typeCombo->currentData().toInt());
}

double OrderDialog::getWeight() const
{
    return weightSpin->value();
}

int OrderDialog::getReserveDay() const
{
    return reserveSpin->value();
}