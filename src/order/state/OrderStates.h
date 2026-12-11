#pragma once

#include <string>

#include "order/state/OrderState.h"

namespace quickbite {

// State pattern - CONCRETE STATES. Each class only knows its own rules and which state comes next.

/** PLACED: paid and waiting for the kitchen. The only state that allows cancelling. */
class PlacedState : public OrderState {
public:
    void next(Order& order) const override;     // -> PREPARING
    void cancel(Order& order) const override;   // -> CANCELLED
    std::string getName() const override { return "PLACED"; }
    bool isFinal() const override { return false; }
};

/** PREPARING: the kitchen is cooking it. */
class PreparingState : public OrderState {
public:
    void next(Order& order) const override;     // -> READY_FOR_PICKUP
    void cancel(Order& order) const override;   // refused
    std::string getName() const override { return "PREPARING"; }
    bool isFinal() const override { return false; }
};

/** READY_FOR_PICKUP: cooked and waiting for a driver. */
class ReadyForPickupState : public OrderState {
public:
    void next(Order& order) const override;     // -> OUT_FOR_DELIVERY
    void cancel(Order& order) const override;   // refused
    std::string getName() const override { return "READY_FOR_PICKUP"; }
    bool isFinal() const override { return false; }
};

/** OUT_FOR_DELIVERY: a driver is on the way. */
class OutForDeliveryState : public OrderState {
public:
    void next(Order& order) const override;     // -> DELIVERED
    void cancel(Order& order) const override;   // refused
    std::string getName() const override { return "OUT_FOR_DELIVERY"; }
    bool isFinal() const override { return false; }
};

/** DELIVERED: final. */
class DeliveredState : public OrderState {
public:
    void next(Order& order) const override;     // refused
    void cancel(Order& order) const override;   // refused
    std::string getName() const override { return "DELIVERED"; }
    bool isFinal() const override { return true; }
};

/** CANCELLED: final. */
class CancelledState : public OrderState {
public:
    void next(Order& order) const override;     // refused
    void cancel(Order& order) const override;   // refused
    std::string getName() const override { return "CANCELLED"; }
    bool isFinal() const override { return true; }
};

}  // namespace quickbite
