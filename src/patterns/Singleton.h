#pragma once

#include <vector>
using namespace std;

#include "patterns/Customer.h"
#include "patterns/Observer.h"
#include "patterns/Order.h"

// =============================================================================================
// SINGLETON PATTERN  (same as the Singleton lab: private constructor + static getInstance())
//
// OrderManager is the one place where all orders live. The Customer, Kitchen, Driver and Admin
// screens all call OrderManager::getInstance(), so they always see the same orders.
// It also owns the four shared observers and registers them on every order it places.
// =============================================================================================

class OrderManager {
private:
    static OrderManager* uniqueInstance;

    OrderManager() {}   // private: nobody else can create a second manager

    vector<Order*> orders;
    int nextId = 1001;

    // The shared observers (Observer pattern)
    CustomerNotifier customerNotifier;
    KitchenDisplay kitchenDisplay;
    DriverDispatcher driverDispatcher;
    SalesReport salesReport;
    vector<OrderObserver*> extraObservers;   // e.g. the live feed of the screens

public:
    static OrderManager* getInstance() {
        if (uniqueInstance == nullptr) {
            uniqueInstance = new OrderManager();
        }
        return uniqueInstance;
    }

    // Gives the paid order an id, registers the observers and announces it as PLACED.
    void placeOrder(Order* order) {
        order->setId(nextId++);
        order->registerObserver(&customerNotifier);
        order->registerObserver(&kitchenDisplay);
        order->registerObserver(&driverDispatcher);
        order->registerObserver(&salesReport);
        for (OrderObserver* o : extraObservers) {
            order->registerObserver(o);
        }
        orders.push_back(order);
        order->notifyObservers();
    }

    // Adds an observer to every order, old and new.
    void addObserverToAllOrders(OrderObserver* o) {
        for (Order* order : orders) order->registerObserver(o);
        extraObservers.push_back(o);
    }

    Order* findById(int id) const {
        for (Order* order : orders) {
            if (order->getId() == id) return order;
        }
        return nullptr;
    }

    vector<Order*> getAllOrders() const { return orders; }

    vector<Order*> getOrdersFor(Customer* customer) const {
        vector<Order*> result;
        for (Order* order : orders) {
            if (order->getCustomer() == customer) result.push_back(order);
        }
        return result;
    }

    int countActive() const {
        int count = 0;
        for (Order* order : orders) {
            if (!order->isFinished()) count++;
        }
        return count;
    }

    KitchenDisplay* getKitchenDisplay() { return &kitchenDisplay; }
    DriverDispatcher* getDriverDispatcher() { return &driverDispatcher; }
    SalesReport* getSalesReport() { return &salesReport; }
};
