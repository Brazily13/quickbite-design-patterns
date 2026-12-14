#include "patterns/Observer.h"

#include <algorithm>

#include "patterns/Customer.h"
#include "patterns/Order.h"
#include "util/Format.h"

// ---------------- CustomerNotifier ----------------

// Picks a message for the new status and sends it to the customer.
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

// Adds the order when it enters the kitchen and removes it when it leaves.
void KitchenDisplay::update(Order* order) {
    string status = order->getStatus();
    bool belongsHere = (status == "PLACED" || status == "PREPARING");
    auto it = find(queue.begin(), queue.end(), order);
    bool isHere = (it != queue.end());

    if (belongsHere && !isHere) queue.push_back(order);   // it just arrived
    if (!belongsHere && isHere) queue.erase(it);          // it left the kitchen
}

// ---------------- DriverDispatcher ----------------

// Adds the order when it is ready for a driver and removes it once delivered or cancelled.
void DriverDispatcher::update(Order* order) {
    string status = order->getStatus();
    bool belongsHere = (status == "READY_FOR_PICKUP" || status == "OUT_FOR_DELIVERY");
    auto it = find(pickups.begin(), pickups.end(), order);
    bool isHere = (it != pickups.end());

    if (belongsHere && !isHere) pickups.push_back(order);
    if (!belongsHere && isHere) pickups.erase(it);
}

// ---------------- SalesReport ----------------

// Counts cancelled and delivered orders. Delivered orders add to revenue.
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
