#pragma once

#include <string>
#include <utility>
#include <vector>
using namespace std;

class Order;

// =============================================================================================
// OBSERVER PATTERN  (same idea as Scenario 2 "Order Status Updates" in Lab 3)
//
//   Subject           OrderSubject   registerObserver / removeObserver / notifyObservers
//   Observer          OrderObserver  update(order)
//   Concrete Subject  Order          notifies every observer each time its state changes
//   Concrete Observers CustomerNotifier, KitchenDisplay, DriverDispatcher, SalesReport
//                      (+ LiveFeed in the console and GuiLiveFeed in the window)
//
// Order never calls the kitchen or the driver by name. A new screen is just a new observer.
// =============================================================================================

// Observer
class OrderObserver {
public:
    virtual void update(Order* order) = 0;
    virtual ~OrderObserver() = default;
};

// Subject
class OrderSubject {
public:
    virtual void registerObserver(OrderObserver* o) = 0;
    virtual void removeObserver(OrderObserver* o) = 0;
    virtual void notifyObservers() = 0;
    virtual ~OrderSubject() = default;
};

// ---------------- Concrete Observers ----------------

// Writes a friendly message into the customer's inbox.
class CustomerNotifier : public OrderObserver {
public:
    void update(Order* order) override;
};

// The kitchen's queue: orders that are PLACED or PREPARING.
class KitchenDisplay : public OrderObserver {
private:
    vector<Order*> queue;

public:
    void update(Order* order) override;
    vector<Order*> getQueue() const { return queue; }
};

// The drivers' list: orders that are READY_FOR_PICKUP or OUT_FOR_DELIVERY.
class DriverDispatcher : public OrderObserver {
private:
    vector<Order*> pickups;

public:
    void update(Order* order) override;
    vector<Order*> getPickups() const { return pickups; }
};

// Revenue and counts for the admin screen.
class SalesReport : public OrderObserver {
private:
    int deliveredCount = 0;
    int cancelledCount = 0;
    double revenue = 0;
    vector<pair<string, double>> revenueByPayment;   // ("Cash", 250.00), ("Card", 300.00), ...

public:
    void update(Order* order) override;
    int getDeliveredCount() const { return deliveredCount; }
    int getCancelledCount() const { return cancelledCount; }
    double getRevenue() const { return revenue; }
    vector<pair<string, double>> getRevenueByPayment() const { return revenueByPayment; }
};
