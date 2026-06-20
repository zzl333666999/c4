#include <QApplication>
#include <QMessageBox>
#include "mainwindow.h"
#include "logindialog.h"
#include "store.h"

int main(int argc, char *argv[])
{   QApplication a(argc, argv);

    // 初始化业务数据
    DronePortingManager droneManager;
    std::vector<Order*> orders;
    DeliverySystem deliverySystem(droneManager, orders);
    std::vector<User> users;
    AuthManager authManager(users);
    AdminManager adminManager(droneManager, users, orders);

    // 预设管理员账户（用于测试）
    authManager.createAdmin("admin", "admin123", "系统管理员");
    // 可选：添加一个测试顾客
    Customer testCust("13800138000", "110101199001011234", "张三", "123456", AddressName::DEZHI);
    users.push_back(testCust);

    // 显示登录对话框
    LoginDialog login(authManager);
    if (login.exec() == QDialog::Accepted) {
        User* currentUser = login.getLoggedInUser();
        MainWindow w(droneManager, orders, deliverySystem, authManager, adminManager, currentUser);
        w.show();
        return a.exec();
    } else {
        return 0;
    }
}