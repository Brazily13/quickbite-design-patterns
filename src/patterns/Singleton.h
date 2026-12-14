#pragma once

#include <vector>
using namespace std;

#include "patterns/Customer.h"
#include "patterns/Observer.h"
#include "patterns/Order.h"

// =============================================================================================
// SINGLETON PATTERN (Singleton lab)
// Singleton: OrderManager (private constructor + static getInstance()).
// Use: the one shared list of all orders. Every screen sees the same orders.
// =============================================================================================

// Stores every order and gives each new order its observers.
class OrderManager {
private:
    static OrderManager* uniqueInstance;   // the only instance

    OrderManager() {}   // private, so no one else can make one

    vector<Order*> orders;   // all orders ever placed
    int nextId = 1001;       // id for the next order

    // Shared observers added to every order
    CustomerNotifier customerNotifier;
    KitchenDisplay kitchenDisplay;
    DriverDispatcher driverDispatcher;
    SalesReport salesReport;
    vector<OrderObserver*> extraObservers;   // more observers, e.g. a screen's live feed

public:
    // Returns the one manager, making it the first time.
    static OrderManager* getInstance() {
        if (uniqueInstance == nullptr) {
            uniqueInstance = new OrderManager();
        }
        return uniqueInstance;
    }

    // Gives the order an id, adds the observers, saves it and announces it.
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

    // Adds an observer to all current and future orders.
    void addObserverToAllOrders(OrderObserver* o) {
        for (Order* order : orders) order->registerObserver(o);
        extraObservers.push_back(o);
    }

    // Returns the order with this id, or nullptr.
    Order* findById(int id) const {
        for (Order* order : orders) {
            if (order->getId() == id) return order;
        }
        return nullptr;
    }

    // Returns all orders.
    vector<Order*> getAllOrders() const { return orders; }

    // Returns the orders of one customer.
    vector<Order*> getOrdersFor(Customer* customer) const {
        vector<Order*> result;
        for (Order* order : orders) {
            if (order->getCustomer() == customer) result.push_back(order);
        }
        return result;
    }

    // Counts orders that are not delivered or cancelled.
    int countActive() const {
        int count = 0;
        for (Order* order : orders) {
            if (!order->isFinished()) count++;
        }
        return count;
    }

    // Getters for the shared observers
    KitchenDisplay* getKitchenDisplay() { return &kitchenDisplay; }
    DriverDispatcher* getDriverDispatcher() { return &driverDispatcher; }
    SalesReport* getSalesReport() { return &salesReport; }
};
