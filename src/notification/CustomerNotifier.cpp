#include "notification/CustomerNotifier.h"

#include "core/Customer.h"
#include "order/Order.h"
#include "order/state/OrderStates.h"
#include "util/Format.h"

namespace quickbite {

void CustomerNotifier::update(Order& order) {
    order.getCustomer().addNotification(messageFor(order));
}

std::string CustomerNotifier::messageFor(const Order& order) {
    std::string id = std::to_string(order.getId());
    if (order.isIn<PlacedState>()) {
        return "Order #" + id + " received. Total " + fixed2(order.getTotal()) + " (" + order.getPaymentMethod() + ").";
    }
    if (order.isIn<PreparingState>()) {
        return "Your order #" + id + " is being prepared.";
    }
    if (order.isIn<ReadyForPickupState>()) {
        return "Your order #" + id + " is ready and waiting for a driver.";
    }
    if (order.isIn<OutForDeliveryState>()) {
        return "Your order #" + id + " is out for delivery!";
    }
    if (order.isIn<DeliveredState>()) {
        return "Order #" + id + " delivered. Enjoy your meal!";
    }
    if (order.isIn<CancelledState>()) {
        return "Order #" + id + " was cancelled.";
    }
    return "Order #" + id + " is now " + order.getStatus() + ".";
}

}  // namespace quickbite
