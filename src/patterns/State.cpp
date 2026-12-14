#include "patterns/State.h"

#include <stdexcept>

#include "patterns/Order.h"

// Each state moves the order to the next state, or throws if the step is not allowed.

// ---------------- PLACED ----------------

void PlacedState::next(Order* order) {
    order->setState(order->getPreparingState());
}

void PlacedState::cancel(Order* order) {
    order->setState(order->getCancelledState());
}

// ---------------- PREPARING ----------------

void PreparingState::next(Order* order) {
    order->setState(order->getReadyForPickupState());
}

void PreparingState::cancel(Order* order) {
    throw runtime_error("Cannot cancel order #" + to_string(order->getId())
                        + ": the kitchen is already preparing it.");
}

// ---------------- READY_FOR_PICKUP ----------------

void ReadyForPickupState::next(Order* order) {
    order->setState(order->getOutForDeliveryState());
}

void ReadyForPickupState::cancel(Order* order) {
    throw runtime_error("Cannot cancel order #" + to_string(order->getId())
                        + ": the food is ready and waiting for a driver.");
}

// ---------------- OUT_FOR_DELIVERY ----------------

void OutForDeliveryState::next(Order* order) {
    order->setState(order->getDeliveredState());
}

void OutForDeliveryState::cancel(Order* order) {
    throw runtime_error("Cannot cancel order #" + to_string(order->getId()) + ": it is already on the way.");
}

// ---------------- DELIVERED ----------------

void DeliveredState::next(Order* order) {
    throw runtime_error("Order #" + to_string(order->getId()) + " is already delivered.");
}

void DeliveredState::cancel(Order* order) {
    throw runtime_error("Cannot cancel order #" + to_string(order->getId()) + ": it was already delivered.");
}

// ---------------- CANCELLED ----------------

void CancelledState::next(Order* order) {
    throw runtime_error("Order #" + to_string(order->getId()) + " was cancelled and cannot move forward.");
}

void CancelledState::cancel(Order* order) {
    throw runtime_error("Order #" + to_string(order->getId()) + " is already cancelled.");
}
