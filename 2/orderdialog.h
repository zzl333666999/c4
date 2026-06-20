#ifndef ORDERDIALOG_H
#define ORDERDIALOG_H

#include <QDialog>
#include "store.h"

QT_BEGIN_NAMESPACE
class QComboBox;
class QDoubleSpinBox;
class QSpinBox;
class QPushButton;
QT_END_NAMESPACE

class OrderDialog : public QDialog
{
    Q_OBJECT
public:
    explicit OrderDialog(QWidget *parent = nullptr);

    GoodType getGoodType() const;
    double getWeight() const;
    int getReserveDay() const;

private:
    QComboBox *typeCombo;
    QDoubleSpinBox *weightSpin;
    QSpinBox *reserveSpin;
    QPushButton *okButton;
    QPushButton *cancelButton;
};

#endif // ORDERDIALOG_H