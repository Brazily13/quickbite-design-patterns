#pragma once

#include <memory>
#include <vector>

#include "notification/CustomerNotifier.h"
#include "notification/DriverDispatcher.h"
#include "notification/KitchenDisplay.h"
#include "notification/SalesReport.h"
#include "order/Order.h"

namespace quickbite {

class Customer;

/**
 * Singleton pattern.
 *
 * The one place where all orders live. Customer, Kitchen, Driver and Admin screens all call
 * OrderManager::getInstance(), so they always see the same orders. It also owns the shared
 * observers and attaches them to every order it places.
 */
class OrderManager {
public:
    /** The only instance. Created on first use; C++11 guarantees this is thread-safe. */
    static OrderManager& getInstance();

    // No copies: there must only ever be one manager.
    OrderManager(const OrderManager&) = delete;
    OrderManager& operator=(const OrderManager&) = delete;

    /** Takes the paid order, gives it an id, attaches all observers and announces it as PLACED. */
    Order& placeOrder(std::unique_ptr<Order> order);

    /** Adds an observer to every existing order and to all future ones. */
    void addGlobalObserver(std::shared_ptr<OrderObserver> observer);

    /** The order with this id, or nullptr. */
    Order* findById(int id) const;

    std::vector<Order*> getAllOrders() const;
    std::vector<Order*> getOrdersFor(const Customer& customer) const;
    int countActive() const;

    KitchenDisplay& getKitchenDisplay()     { return kitchenDisplay_; }
    DriverDispatcher& getDriverDispatcher() { return driverDispatcher_; }
    SalesReport& getSalesReport()           { return salesReport_; }

private:
    OrderManager() = default;   // private: nobody else can create a second manager

    std::vector<std::unique_ptr<Order>> orders_;
    int nextId_ = 1001;

    CustomerNotifier customerNotifier_;
    KitchenDisplay kitchenDisplay_;
    DriverDispatcher driverDispatcher_;
    SalesReport salesReport_;
    std::vector<std::shared_ptr<OrderObserver>> extraObservers_;
};

}  // namespace quickbite
