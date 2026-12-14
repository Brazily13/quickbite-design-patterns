#include "patterns/Observer.h"

#include <algorithm>

#include "patterns/Customer.h"
#include "patterns/Order.h"
#include "util/Format.h"

// ---------------- CustomerNotifier ----------------

void CustomerNotifier::update(Order* order) {
    string id = to_string(order->getId());
    string status = order->getStatus();
    string message;
    if (status == "PLACED") {
        message = "Order #" + id + " received. Total " + fixed2(order->getTotal()) + " ("
                  + order->getPaymentMethod() + ").";
    } else if (status == "PREPARING") {
        message = "Your order #" + id + " is being prepared.";
    } else if (status == "READY_FOR_PICKUP") {
        message = "Your order #" + id + " is ready and waiting for a driver.";
    } else if (status == "OUT_FOR_DELIVERY") {
        message = "Your order #" + id + " is out for delivery!";
    } else if (status == "DELIVERED") {
        message = "Order #" + id + " delivered. Enjoy your meal!";
    } else if (status == "CANCELLED") {
        message = "Order #" + id + " was cancelled.";
    }
    order->getCustomer()->addNotification(message);
}

// ---------------- KitchenDisplay ----------------

void KitchenDisplay::update(Order* order) {
    string status = order->getStatus();
    bool belongsHere = (status == "PLACED" || status == "PREPARING");
    auto it = find(queue.begin(), queue.end(), order);
    bool isHere = (it != queue.end());

    if (belongsHere && !isHere) queue.push_back(order);   // a new order arrived
    if (!belongsHere && isHere) queue.erase(it);          // it left the kitchen
}

// ---------------- DriverDispatcher ----------------

void DriverDispatcher::update(Order* order) {
    string status = order->getStatus();
    bool belongsHere = (status == "READY_FOR_PICKUP" || status == "OUT_FOR_DELIVERY");
    auto it = find(pickups.begin(), pickups.end(), order);
    bool isHere = (it != pickups.end());

    if (belongsHere && !isHere) pickups.push_back(order);
    if (!belongsHere && isHere) pickups.erase(it);
}

// ---------------- SalesReport ----------------

void SalesReport::update(Order* order) {
    if (order->getStatus() == "CANCELLED") {
        cancelledCount++;
    } else if (order->getStatus() == "DELIVERED") {
        deliveredCount++;
        revenue += order->getTotal();
        for (auto& entry : revenueByPayment) {
            if (entry.first == order->getPaymentMethod()) {
                entry.second += order->getTotal();
                return;
            }
        }
        revenueByPayment.push_back({order->getPaymentMethod(), order->getTotal()});
    }
}
