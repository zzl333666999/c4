#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QListWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>
#include "store.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(DronePortingManager &dm,
               std::vector<Order*> &ords,
               DeliverySystem &ds,
               AuthManager &am,
               AdminManager &adm,
               User* currentUser,
               QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 无人机管理
    void onRefreshButtonClicked();
    void onAddDroneButtonClicked();

    // 订单管理（顾客）
    void onCreateOrderButtonClicked();
    void onCancelOrderButtonClicked();
    void refreshOrderTable();

    // 用户管理（管理员）
    void onUnfreezeUserButtonClicked();
    void refreshUserTable();

private:
    Ui::MainWindow *ui;

    // 业务对象引用
    DronePortingManager &droneManager;
    std::vector<Order*> &orders;
    DeliverySystem &deliverySystem;
    AuthManager &authManager;
    AdminManager &adminManager;
    User* currentUser;   // 当前登录用户

    // UI控件指针（从ui中获取）
    QTabWidget *tabWidget;
    QListWidget *droneListWidget;
    QTextEdit *logTextEdit;
    QPushButton *refreshButton;
    QPushButton *addDroneButton;

    // 订单标签页控件
    QTableWidget *orderTable;
    QPushButton *createOrderButton;
    QPushButton *cancelOrderButton;

    // 管理标签页控件
    QTableWidget *userTable;
    QPushButton *unfreezeButton;
    QLabel *statsLabel;
    QTableWidget *abnormalOrderTable;
    QTableWidget *violationTable;

    void setupUI();                 // 动态创建或获取UI控件
    void updateDroneList();
    void appendLog(const QString &msg);
    bool isCustomer() const;
    bool isAdmin() const;
};
std::vector<User>& users;
#endif // MAINWINDOW_H