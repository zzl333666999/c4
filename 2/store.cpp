#include "store.h"

// ========== 静态成员初始化 ==========
int User::NextUserId = 10001;
int Drone::NextDroneId = 10001;
int Order::NextOrderId = 10001;

// ========== 辅助函数实现 ==========

string getAddressName(AddressName addr)
{
    switch (addr)
    {
    case AddressName::DEZHI:
        return "德智";
    case AddressName::TIANMA:
        return "天马";
    case AddressName::CENTER:
        return "中心";
    case AddressName::ZONGHE:
        return "综合";
    case AddressName::DONGFANGHONG:
        return "东方红";
    default:
        return "未知";
    }
}

string getCurrentTimeString()
{
    time_t now = time(nullptr);
    struct tm *local = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);
    return string(buffer);
}

string getOrderStatusName(OrderStatus status)
{
    switch (status)
    {
    case OrderStatus::READY:
        return "待配送";
    case OrderStatus::DELIVERING:
        return "配送中";
    case OrderStatus::FINISHED:
        return "已完成";
    case OrderStatus::CANCELLED:
        return "已取消";
    default:
        return "未知";
    }
}

// ========== User 类实现 ==========

User::User(string phonenumber, string idcard, string username, string password, AddressName deliveraddress, UserType type)
    : UserId(NextUserId), PhoneNumber(phonenumber), IdCard(idcard), UserName(username),
      Password(password), DeliverAddress(deliveraddress), Type(type),
      isFrozen(false), OrderCancelledCount(0), Compensation(0)
{
    NextUserId++;
}

bool User::login(string password)
{
    return Password == password && !isFrozen;
}

void User::cancelOrder(int orderId)
{
    OrderCancelledCount++;

    if (OrderCancelledCount >= 3)
    {
        isFrozen = true;
        Compensation += 50;

        ViolationRecord vr;
        vr.userId = UserId;
        vr.orderId = orderId;
        vr.cancelTime = getCurrentTimeString();
        vr.compensationFee = 50;
        ViolationRecords.push_back(vr);
    }
}

void User::addOrderHistory(int orderId)
{
    OrderHistory.push_back(orderId);
}

void User::unfreeze()
{
    isFrozen = false;
    OrderCancelledCount = 0;
}

// ========== 用户派生类实现 ==========

Customer::Customer(string phonenumber, string idcard, string username, string password, AddressName deliveraddress)
    : User(phonenumber, idcard, username, password, deliveraddress, UserType::CUSTOM)
{
}

Porter::Porter(string phonenumber, string idcard, string username, string password)
    : User(phonenumber, idcard, username, password, AddressName::CENTER, UserType::PORTER)
{
}

Admin::Admin(string phonenumber, string idcard, string username, string password)
    : User(phonenumber, idcard, username, password, AddressName::CENTER, UserType::ADMIN)
{
}

// ========== Drone 类实现 ==========

double Drone::setGoodWeightMax(int dronetier)
{
    switch (dronetier)
    {
    case 1:
        return 5;
    case 2:
        return 20;
    case 3:
        return 50;
    default:
        return 5;
    }
}

int Drone::requireDroneTier(GoodType type)
{
    switch (type)
    {
    case GoodType::NORMAL:
        return 1;
    case GoodType::FRESH:
        return 2;
    case GoodType::MEDICINE:
        return 2;
    case GoodType::VALUABLE:
        return 3;
    default:
        return 5;
    }
}

Drone::Drone(int dronetier, int maxorderamount)
    : DroneId(NextDroneId), DroneTier(dronetier), Status(DroneStatus::IDLE),
      MaxOrderAmount(maxorderamount), GoodWeightCurrent(0.0),
      GoodWeightMax(setGoodWeightMax(dronetier)),
      returnStartTime(0), returnTime(0), currentOrderId(-1), FinishedOrderAmount(0),
      lastResetDate(time(nullptr))
{
    NextDroneId++;
}

void Drone::resetDailyTasks()
{
    time_t now = time(nullptr);
    struct tm *last = localtime(&lastResetDate);
    struct tm *current = localtime(&now);

    if (current->tm_mday != last->tm_mday ||
        current->tm_mon != last->tm_mon ||
        current->tm_year != last->tm_year)
    {
        FinishedOrderAmount = 0;
        lastResetDate = now;
    }
}

int Drone::getRemainingCapacity()
{
    resetDailyTasks();
    return MaxOrderAmount - FinishedOrderAmount;
}

bool Drone::hasCapacity()
{
    return getRemainingCapacity() > 0;
}

int Drone::getTodayTaskCount()
{
    resetDailyTasks();
    return FinishedOrderAmount;
}

bool Drone::canDeliver(GoodType type, double weight)
{
    if (requireDroneTier(type) <= DroneTier && weight <= GoodWeightMax - GoodWeightCurrent && Status == DroneStatus::IDLE)
        return true;
    else
        return false;
}

int Drone::getRestOrderAmount()
{
    return MaxOrderAmount - FinishedOrderAmount;
}

void Drone::assignOrder(int orderid, double returntime)
{
    currentOrderId = orderid;
    returnTime = returntime;
    returnStartTime = 0;
    FinishedOrderAmount++;
    Status = DroneStatus::BUSY;
}

void Drone::Returning()
{
    returnStartTime = time(nullptr);
}

void Drone::checkReturn()
{
    if (Status != DroneStatus::BUSY || returnStartTime == 0)
        return;

    time_t now = time(nullptr);
    double elapsed = difftime(now, returnStartTime);

    if (elapsed >= returnTime)
    {
        Status = DroneStatus::IDLE;
        returnStartTime = 0;
        returnTime = 0;
    }
}

// ========== DronePortingManager 实现 ==========

void DronePortingManager::addDrone(const Drone &drone)
{
    DroneList.push_back(drone);
}

Drone* DronePortingManager::assignDrone(GoodType type, double weight)
{
    for (auto &drone : DroneList)
    {
        if (drone.canDeliver(type, weight) && drone.getRestOrderAmount() > 0)
        {
            return &drone;
        }
    }
    return nullptr;
}

Drone* DronePortingManager::findDrone(int droneid)
{
    for (auto &drone : DroneList)
    {
        if (drone.getDroneId() == droneid)
        {
            return &drone;
        }
    }
    return nullptr;
}

void DronePortingManager::updateAllDrones()
{
    for (auto &drone : DroneList)
    {
        drone.checkReturn();
    }
}

void DronePortingManager::showAllDrones()
{
    std::cout << "\n=== 无人机状态 ===" << std::endl;
    for (auto &drone : DroneList)
    {
        std::cout << "无人机" << drone.getDroneId()
                  << " | 状态: " << (drone.isIdle() ? "空闲" : "忙碌")
                  << " | 剩余配额: " << drone.getRestOrderAmount()
                  << std::endl;
    }
}

// ========== Order 类实现 ==========

void Order::setDeliveryTime(AddressName address)
{
    OrderDeliveryTime = 10 * abs(static_cast<int>(address) - static_cast<int>(AddressName::CENTER));
    if (OrderDeliveryTime < 5)
        OrderDeliveryTime = 5;
}

void Order::setDeliveryFee(GoodType type, double weight)
{
    switch (type)
    {
    case GoodType::NORMAL:
        OrderDeliveryFee = 10 + 2 * weight;
        break;
    case GoodType::FRESH:
        OrderDeliveryFee = 20 + 4 * weight;
        break;
    case GoodType::MEDICINE:
        OrderDeliveryFee = 30 + 4 * weight;
        break;
    case GoodType::VALUABLE:
        OrderDeliveryFee = 50 + 5 * weight;
        break;
    default:
        break;
    }
}

Order::Order(DronePortingManager &dronemanager, Customer &customer, GoodType type, double weight, int reserveDay)
    : assignedDroneId(-1), OrderId(NextOrderId), Status(OrderStatus::READY),
      OrderCustomerAddress(customer.getAddress()), OrderCustomerId(customer.getId()),
      Type(type), OrderWeight(weight), OrderAcceptanceTime(0),
      ReserveDay(reserveDay), GoodsStatus("待配送"),
      EstimatedArrivalTime(0)
{
    NextOrderId++;

    DeliveryRoute = "仓库 → " + customer.getName();

    Drone *drone = nullptr;
    int AttemptCount = 0;

    while (AttemptCount < 5)
    {
        AttemptCount++;
        drone = dronemanager.assignDrone(Type, OrderWeight);

        if (drone != nullptr)
        {
            setDeliveryTime(OrderCustomerAddress);
            setDeliveryFee(Type, OrderWeight);

            assignedDroneId = drone->getDroneId();

            time_t now = time(nullptr);
            time_t reserveSeconds = static_cast<time_t>(reserveDay) * 24 * 3600;
            EstimatedArrivalTime = now + reserveSeconds + static_cast<time_t>(OrderDeliveryTime * 60);

            double returnTime = OrderDeliveryTime * 0.8;
            if (returnTime < 5)
                returnTime = 5;
            drone->assignOrder(OrderId, returnTime);

            startDelivery();
            return;
        }

        std::this_thread::sleep_for(std::chrono::seconds(2));
    }

    Status = OrderStatus::CANCELLED;
    GoodsStatus = "已取消";
}

void Order::startDelivery()
{
    Status = OrderStatus::DELIVERING;
    OrderAcceptanceTime = time(nullptr);
    GoodsStatus = "配送中";
}

void Order::checkCompletion()
{
    if (Status != OrderStatus::DELIVERING)
        return;

    time_t now = time(nullptr);
    double elapsed = difftime(now, OrderAcceptanceTime);

    if (elapsed >= OrderDeliveryTime)
    {
        Status = OrderStatus::FINISHED;
        GoodsStatus = "已送达";
    }
}

time_t Order::EstimatedDeliveryTime()
{
    return OrderAcceptanceTime + static_cast<time_t>(OrderDeliveryTime * 60);
}

bool Order::cancel(Customer &customer)
{
    if (Status != OrderStatus::FINISHED && Status != OrderStatus::CANCELLED &&
        customer.getId() == OrderCustomerId && customer.getisFrozen() == false)
    {
        Status = OrderStatus::CANCELLED;
        GoodsStatus = "已取消";
        customer.cancelOrder(OrderId);
        return true;
    }
    else
        return false;
}

string Order::getEstimatedArrivalTimeString()
{
    struct tm *local = localtime(&EstimatedArrivalTime);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", local);
    return string(buffer);
}

bool Order::isWaitingTimeout()
{
    if (Status != OrderStatus::READY)
        return false;
    if (OrderAcceptanceTime == 0)
        return false;

    time_t now = time(nullptr);
    double elapsed = difftime(now, OrderAcceptanceTime);
    return elapsed >= 30;
}

// ========== DeliverySystem 实现 ==========

DeliverySystem::DeliverySystem(DronePortingManager &dm, std::vector<Order *> &ords)
    : droneManager(dm), orders(ords) {}

void DeliverySystem::update()
{
    for (auto *order : orders)
    {
        if (order->getOrderStatus() == OrderStatus::DELIVERING)
        {
            order->checkCompletion();
        }
    }

    for (auto *order : orders)
    {
        if (order->getOrderStatus() == OrderStatus::FINISHED)
        {
            Drone *drone = droneManager.findDrone(order->getAssignedDroneId());
            if (drone != nullptr && drone->getDroneStatus() == DroneStatus::BUSY)
            {
                drone->Returning();
            }
        }
    }

    droneManager.updateAllDrones();
}

Order* DeliverySystem::findOrder(int orderId)
{
    for (auto *order : orders)
    {
        if (order->getOrderId() == orderId)
            return order;
    }
    return nullptr;
}

std::vector<Order *> DeliverySystem::getOrdersByStatus(OrderStatus status)
{
    std::vector<Order *> result;
    for (auto *order : orders)
    {
        if (order->getOrderStatus() == status)
            result.push_back(order);
    }
    return result;
}

int DeliverySystem::getOrderCountByStatus(OrderStatus status)
{
    int count = 0;
    for (auto *order : orders)
    {
        if (order->getOrderStatus() == status)
            count++;
    }
    return count;
}

void DeliverySystem::showAllOrders()
{
    std::cout << "\n=== 订单列表 ===" << std::endl;
    for (auto *order : orders)
    {
        std::cout << "订单" << order->getOrderId()
                  << " | 状态: " << getOrderStatusName(order->getOrderStatus())
                  << " | 无人机: " << order->getAssignedDroneId()
                  << std::endl;
    }
}

// ========== AuthManager 实现 ==========

AuthManager::AuthManager(std::vector<User> &us) : users(us) {}

bool AuthManager::registerUser(string phone, string idcard, string name, string password, AddressName addr)
{
    for (auto &u : users)
    {
        if (u.getPhone() == phone)
            return false;
    }

    User newUser(phone, idcard, name, password, addr, UserType::CUSTOM);
    users.push_back(newUser);
    return true;
}

User* AuthManager::loginUser(string phone, string password)
{
    for (auto &u : users)
    {
        if (u.getPhone() == phone && u.login(password))
            return &u;
    }
    return nullptr;
}

void AuthManager::createAdmin(string phone, string password, string name)
{
    User admin(phone, "admin", name, password, AddressName::CENTER, UserType::ADMIN);
    users.push_back(admin);
}

// ========== AdminManager 实现 ==========

AdminManager::AdminManager(DronePortingManager &dm, std::vector<User> &us, std::vector<Order *> &ords)
    : droneManager(dm), users(us), orders(ords) {}

int AdminManager::getDailyOrderCount()
{
    return orders.size();
}

double AdminManager::getDeliverySuccessRate()
{
    if (orders.empty())
        return 100.0;

    int delivered = 0;
    for (auto *order : orders)
    {
        if (order->getOrderStatus() == OrderStatus::FINISHED)
            delivered++;
    }
    return (double)delivered / orders.size() * 100.0;
}

std::vector<Order *> AdminManager::getAbnormalOrders()
{
    std::vector<Order *> result;
    for (auto *order : orders)
    {
        if (order->getOrderStatus() == OrderStatus::CANCELLED)
            result.push_back(order);
    }
    return result;
}

std::vector<ViolationRecord> AdminManager::getAllViolations()
{
    std::vector<ViolationRecord> all;
    for (auto &user : users)
    {
        auto records = user.getViolationRecords();
        all.insert(all.end(), records.begin(), records.end());
    }
    return all;
}

bool AdminManager::unfreezeUser(int userId)
{
    for (auto &user : users)
    {
        if (user.getId() == userId && user.getisFrozen())
        {
            user.unfreeze();
            return true;
        }
    }
    return false;
}

void AdminManager::showDroneStatus()
{
    droneManager.showAllDrones();
}