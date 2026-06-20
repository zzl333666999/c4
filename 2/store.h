#ifndef STORE_H
#define STORE_H

#include <iostream>
#include <string>
#include <cmath>
#include <ctime>
#include <chrono>
#include <thread>
#include <vector>

using std::string;

// ========== 枚举定义 ==========

enum class UserType
{
    CUSTOM,
    PORTER,
    ADMIN
};

enum class GoodType
{
    NORMAL,
    FRESH,
    MEDICINE,
    VALUABLE
};

enum class DroneStatus
{
    IDLE,
    BUSY,
    REPAIR
};

enum class OrderStatus
{
    READY,
    DELIVERING,
    FINISHED,
    CANCELLED
};

enum class AddressName
{
    DEZHI = 0,
    TIANMA = 1,
    CENTER = 2,
    ZONGHE = 3,
    DONGFANGHONG = 4
};

// ========== 辅助函数 ==========

string getAddressName(AddressName addr);
string getCurrentTimeString();
string getOrderStatusName(OrderStatus status);

// ========== ViolationRecord 结构体 ==========

struct ViolationRecord
{
    int userId;
    int orderId;
    string cancelTime;
    double compensationFee;
};

// ========== User 类 ==========

class User
{
    static int NextUserId;
    int UserId;
    string PhoneNumber;
    string IdCard;
    string UserName;
    AddressName DeliverAddress;
    UserType Type;
    string Password;
    bool isFrozen;
    int OrderCancelledCount;
    double Compensation;
    std::vector<ViolationRecord> ViolationRecords;
    std::vector<int> OrderHistory;

public:
    User(string phonenumber, string idcard, string username, string password, AddressName deliveraddress, UserType type);

    bool login(string password);

    AddressName getAddress() { return DeliverAddress; }
    int getId() { return UserId; }
    string getName() { return UserName; }
    string getPhone() { return PhoneNumber; }
    UserType getType() { return Type; }
    bool getisFrozen() { return isFrozen; }
    int getCancelledCount() { return OrderCancelledCount; }
    double getCompensation() { return Compensation; }
    std::vector<ViolationRecord> getViolationRecords() { return ViolationRecords; }
    std::vector<int> getOrderHistory() { return OrderHistory; }

    void cancelOrder(int orderId);
    void addOrderHistory(int orderId);
    void unfreeze();
};

// ========== 用户派生类 ==========

class Customer : public User
{
public:
    Customer(string phonenumber, string idcard, string username, string password, AddressName deliveraddress);
};

class Porter : public User
{
public:
    Porter(string phonenumber, string idcard, string username, string password);
};

class Admin : public User
{
public:
    Admin(string phonenumber, string idcard, string username, string password);
};

// ========== Drone 类 ==========

class Drone
{
    static int NextDroneId;
    int DroneId;
    int DroneTier;
    double GoodWeightCurrent;
    const double GoodWeightMax;
    DroneStatus Status;
    const int MaxOrderAmount;
    int FinishedOrderAmount;
    time_t returnStartTime;
    double returnTime;
    int currentOrderId;
    time_t lastResetDate;

    double setGoodWeightMax(int dronetier);
    int requireDroneTier(GoodType type);

public:
    Drone(int dronetier, int maxorderamount);

    void resetDailyTasks();
    int getRemainingCapacity();
    bool hasCapacity();
    int getTodayTaskCount();

    void setDroneStatus(DroneStatus status) { Status = status; }
    DroneStatus getDroneStatus() { return Status; }

    bool canDeliver(GoodType type, double weight);
    int getRestOrderAmount();

    void assignOrder(int orderid, double returntime);
    void Returning();
    void checkReturn();

    int getDroneId() { return DroneId; }
    int getCurrentOrderId() const { return currentOrderId; }
    bool isIdle() const { return Status == DroneStatus::IDLE; }
};

// ========== DronePortingManager 类 ==========

class DronePortingManager
{
    std::vector<Drone> DroneList;

public:
    void addDrone(const Drone &drone);
    Drone* assignDrone(GoodType type, double weight);
    Drone* findDrone(int droneid);
    void updateAllDrones();
    void showAllDrones();

    // 新增：返回所有无人机的 const 引用，供界面遍历
    const std::vector<Drone>& getDrones() const { return DroneList; }
};

// ========== Order 类 ==========

class Order
{
    int OrderId;
    static int NextOrderId;
    double OrderDeliveryTime;
    double OrderDeliveryFee;
    double OrderWeight;
    GoodType Type;
    time_t OrderAcceptanceTime;
    AddressName OrderCustomerAddress;
    int OrderCustomerId;
    int assignedDroneId;
    OrderStatus Status;
    int ReserveDay;
    string DeliveryRoute;
    string GoodsStatus;
    time_t EstimatedArrivalTime;

    void setDeliveryTime(AddressName address);
    void setDeliveryFee(GoodType type, double weight);

public:
    Order(DronePortingManager &dronemanager, Customer &customer, GoodType type, double weight, int reserveDay);

    void startDelivery();
    void checkCompletion();
    time_t EstimatedDeliveryTime();
    bool cancel(Customer &customer);

    OrderStatus getOrderStatus() { return Status; }
    double getDeliveryTime() { return OrderDeliveryTime; }
    double getReturnTime() const { return OrderDeliveryTime * 0.8; }
    int getAssignedDroneId() const { return assignedDroneId; }
    int getOrderId() const { return OrderId; }
    string getRoute() { return DeliveryRoute; }
    string getGoodsStatus() { return GoodsStatus; }
    time_t getEstimatedArrivalTime() { return EstimatedArrivalTime; }
    string getEstimatedArrivalTimeString();
    int getReserveDay() { return ReserveDay; }

    bool isWaitingTimeout();
};

// ========== DeliverySystem 类 ==========

class DeliverySystem
{
private:
    DronePortingManager &droneManager;
    std::vector<Order *> &orders;

public:
    DeliverySystem(DronePortingManager &dm, std::vector<Order *> &ords);

    void update();
    std::vector<Order *> &getOrders() { return orders; }
    void addOrder(Order *order) { orders.push_back(order); }
    Order* findOrder(int orderId);
    std::vector<Order *> getOrdersByStatus(OrderStatus status);
    int getTotalOrderCount() { return orders.size(); }
    int getOrderCountByStatus(OrderStatus status);
    void showAllOrders();
};

// ========== AuthManager 类 ==========

class AuthManager
{
private:
    std::vector<User> &users;

public:
    AuthManager(std::vector<User> &us);

    bool registerUser(string phone, string idcard, string name, string password, AddressName addr);
    User* loginUser(string phone, string password);
    void createAdmin(string phone, string password, string name);
};

// ========== AdminManager 类 ==========

class AdminManager
{
private:
    DronePortingManager &droneManager;
    std::vector<User> &users;
    std::vector<Order *> &orders;

public:
    AdminManager(DronePortingManager &dm, std::vector<User> &us, std::vector<Order *> &ords);

    int getDailyOrderCount();
    double getDeliverySuccessRate();
    std::vector<Order *> getAbnormalOrders();
    std::vector<ViolationRecord> getAllViolations();
    bool unfreezeUser(int userId);
    void showDroneStatus();
};

#endif // STORE_H