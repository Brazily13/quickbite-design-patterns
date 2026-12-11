#include "order/state/OrderStates.h"

#include <memory>

#include "order/Order.h"

namespace quickbite {

namespace {

std::string orderRef(const Order& order) {
    return "#" + std::to_string(order.getId());
}

}  // namespace

// ---------------- PLACED ----------------

void PlacedState::next(Order& order) const {
    order.setState(std::make_shared<PreparingState>());
}

void PlacedState::cancel(Order& order) const {
    order.setState(std::make_shared<CancelledState>());
}

// ---------------- PREPARING ----------------

void PreparingState::next(Order& order) const {
    order.setState(std::make_shared<ReadyForPickupState>());
}

void PreparingState::cancel(Order& order) const {
    throw IllegalTransition("Cannot cancel order " + orderRef(order) + ": the kitchen is already preparing it.");
}

// ---------------- READY_FOR_PICKUP ----------------

void ReadyForPickupState::next(Order& order) const {
    order.setState(std::make_shared<OutForDeliveryState>());
}

void ReadyForPickupState::cancel(Order& order) const {
    throw IllegalTransition("Cannot cancel order " + orderRef(order)
                            + ": the food is ready and waiting for a driver.");
}

// ---------------- OUT_FOR_DELIVERY ----------------

void OutForDeliveryState::next(Order& order) const {
    order.setState(std::make_shared<DeliveredState>());
}

void OutForDeliveryState::cancel(Order& order) const {
    throw IllegalTransition("Cannot cancel order " + orderRef(order) + ": it is already on the way.");
}

// ---------------- DELIVERED ----------------

void DeliveredState::next(Order& order) const {
    throw IllegalTransition("Order " + orderRef(order) + " is already delivered.");
}

void DeliveredState::cancel(Order& order) const {
    throw IllegalTransition("Cannot cancel order " + orderRef(order) + ": it was already delivered.");
}

// ---------------- CANCELLED ----------------

void CancelledState::next(Order& order) const {
    throw IllegalTransition("Order " + orderRef(order) + " was cancelled and cannot move forward.");
}

void CancelledState::cancel(Order& order) const {
    throw IllegalTransition("Order " + orderRef(order) + " is already cancelled.");
}

}  // namespace quickbite
