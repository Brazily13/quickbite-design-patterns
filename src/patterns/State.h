#pragma once

#include <string>
using namespace std;

class Order;

// =============================================================================================
// STATE PATTERN
// Context: Order. State: OrderState.
// Concrete States: PlacedState, PreparingState, ReadyForPickupState,
// OutForDeliveryState, DeliveredState, CancelledState.
// Use: each order step knows its own rules, so Order needs no status if-checks.
//
//   PLACED -> PREPARING -> READY_FOR_PICKUP -> OUT_FOR_DELIVERY -> DELIVERED
//     |
//     +-> CANCELLED   (only while PLACED)
//
// A step that is not allowed throws runtime_error with the reason.
// =============================================================================================

// State: one step of an order.
class OrderState {
public:
    virtual void next(Order* order) = 0;     // move the order forward
    virtual void cancel(Order* order) = 0;   // try to cancel the order
    virtual string getName() const = 0;      // status name, e.g. "PLACED"
    virtual bool isFinished() const = 0;   // true for DELIVERED and CANCELLED
    virtual ~OrderState() = default;
};

// ---------------- Concrete States ----------------

// Just placed. Can move on or be cancelled.
class PlacedState : public OrderState {
public:
    void next(Order* order) override;     // -> PREPARING
    void cancel(Order* order) override;   // -> CANCELLED
    string getName() const override { return "PLACED"; }
    bool isFinished() const override { return false; }
};

// The kitchen is cooking.
class PreparingState : public OrderState {
public:
    void next(Order* order) override;     // -> READY_FOR_PICKUP
    void cancel(Order* order) override;   // refused
    string getName() const override { return "PREPARING"; }
    bool isFinished() const override { return false; }
};

// Cooked and waiting for a driver.
class ReadyForPickupState : public OrderState {
public:
    void next(Order* order) override;     // -> OUT_FOR_DELIVERY
    void cancel(Order* order) override;   // refused
    string getName() const override { return "READY_FOR_PICKUP"; }
    bool isFinished() const override { return false; }
};

// The driver is on the way.
class OutForDeliveryState : public OrderState {
public:
    void next(Order* order) override;     // -> DELIVERED
    void cancel(Order* order) override;   // refused
    string getName() const override { return "OUT_FOR_DELIVERY"; }
    bool isFinished() const override { return false; }
};

// Done. Nothing more can happen.
class DeliveredState : public OrderState {
public:
    void next(Order* order) override;     // refused
    void cancel(Order* order) override;   // refused
    string getName() const override { return "DELIVERED"; }
    bool isFinished() const override { return true; }
};

// Cancelled. Nothing more can happen.
class CancelledState : public OrderState {
public:
    void next(Order* order) override;     // refused
    void cancel(Order* order) override;   // refused
    string getName() const override { return "CANCELLED"; }
    bool isFinished() const override { return true; }
};
