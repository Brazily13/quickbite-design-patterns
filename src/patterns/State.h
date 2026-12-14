#pragma once

#include <string>
using namespace std;

class Order;

// =============================================================================================
// STATE PATTERN  (not in the labs: written in the same style as Strategy)
//
//   Context         Order        holds its current state and delegates next() / cancel() to it
//   State           OrderState   one interface for every step of the order
//   Concrete States PlacedState, PreparingState, ReadyForPickupState,
//                   OutForDeliveryState, DeliveredState, CancelledState
//
//   PLACED -> PREPARING -> READY_FOR_PICKUP -> OUT_FOR_DELIVERY -> DELIVERED
//     |
//     +-> CANCELLED   (only allowed while PLACED)
//
// Order has no "if (status == ...)" checks: each state knows its own rules and the next state.
// When an action is not allowed, the state refuses it by throwing runtime_error with the reason.
// =============================================================================================

// State
class OrderState {
public:
    virtual void next(Order* order) = 0;
    virtual void cancel(Order* order) = 0;
    virtual string getName() const = 0;
    virtual bool isFinished() const = 0;   // true for DELIVERED and CANCELLED
    virtual ~OrderState() = default;
};

// ---------------- Concrete States ----------------

class PlacedState : public OrderState {
public:
    void next(Order* order) override;     // -> PREPARING
    void cancel(Order* order) override;   // -> CANCELLED
    string getName() const override { return "PLACED"; }
    bool isFinished() const override { return false; }
};

class PreparingState : public OrderState {
public:
    void next(Order* order) override;     // -> READY_FOR_PICKUP
    void cancel(Order* order) override;   // refused
    string getName() const override { return "PREPARING"; }
    bool isFinished() const override { return false; }
};

class ReadyForPickupState : public OrderState {
public:
    void next(Order* order) override;     // -> OUT_FOR_DELIVERY
    void cancel(Order* order) override;   // refused
    string getName() const override { return "READY_FOR_PICKUP"; }
    bool isFinished() const override { return false; }
};

class OutForDeliveryState : public OrderState {
public:
    void next(Order* order) override;     // -> DELIVERED
    void cancel(Order* order) override;   // refused
    string getName() const override { return "OUT_FOR_DELIVERY"; }
    bool isFinished() const override { return false; }
};

class DeliveredState : public OrderState {
public:
    void next(Order* order) override;     // refused
    void cancel(Order* order) override;   // refused
    string getName() const override { return "DELIVERED"; }
    bool isFinished() const override { return true; }
};

class CancelledState : public OrderState {
public:
    void next(Order* order) override;     // refused
    void cancel(Order* order) override;   // refused
    string getName() const override { return "CANCELLED"; }
    bool isFinished() const override { return true; }
};
