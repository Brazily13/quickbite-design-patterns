#pragma once

#include <string>
#include <utility>
#include <vector>
using namespace std;

class Order;

// =============================================================================================
// OBSERVER PATTERN (Lab 3, Scenario 2 "Order Status Updates")
// Subject: OrderSubject. Observer: OrderObserver. Concrete Subject: Order.
// Concrete Observers: CustomerNotifier, KitchenDisplay, DriverDispatcher, SalesReport,
// plus LiveFeed (console) and GuiLiveFeed (window).
// Use: when an order changes, every screen is told. Order does not know who is listening.
// =============================================================================================

// Observer: anything that wants to hear about order changes.
class OrderObserver {
public:
    virtual void update(Order* order) = 0;   // called when the order changes
    virtual ~OrderObserver() = default;
};

// Subject: something observers can sign up to.
class OrderSubject {
public:
    virtual void registerObserver(OrderObserver* o) = 0;
    virtual void removeObserver(OrderObserver* o) = 0;
    virtual void notifyObservers() = 0;
    virtual ~OrderSubject() = default;
};

// ---------------- Concrete Observers ----------------

// Sends a message to the customer's inbox.
class CustomerNotifier : public OrderObserver {
public:
    void update(Order* order) override;
};

// Keeps the kitchen's list: orders that are PLACED or PREPARING.
class KitchenDisplay : public OrderObserver {
private:
    vector<Order*> queue;   // orders the kitchen is working on

public:
    void update(Order* order) override;
    vector<Order*> getQueue() const { return queue; }
};

// Keeps the drivers' list: orders that are READY_FOR_PICKUP or OUT_FOR_DELIVERY.
class DriverDispatcher : public OrderObserver {
private:
    vector<Order*> pickups;   // orders waiting for or on the way with a driver

public:
    void update(Order* order) override;
    vector<Order*> getPickups() const { return pickups; }
};

// Counts orders and adds up revenue for the admin screen.
class SalesReport : public OrderObserver {
private:
    int deliveredCount = 0;
    int cancelledCount = 0;
    double revenue = 0;
    vector<pair<string, double>> revenueByPayment;   // revenue per payment method, e.g. ("Cash", 250)

public:
    void update(Order* order) override;
    // Getters
    int getDeliveredCount() const { return deliveredCount; }
    int getCancelledCount() const { return cancelledCount; }
    double getRevenue() const { return revenue; }
    vector<pair<string, double>> getRevenueByPayment() const { return revenueByPayment; }
};
