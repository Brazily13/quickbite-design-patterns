#pragma once

#include <string>
#include <vector>
using namespace std;

#include "patterns/Customer.h"
#include "patterns/MenuItem.h"
#include "patterns/Observer.h"
#include "patterns/State.h"

// =============================================================================================
// Order: one customer's order.
// State    -> Context (next() and cancel() go to the current state).
// Observer -> Concrete Subject (every state change calls notifyObservers()).
// =============================================================================================

// One order: its items, its status and its charges.
class Order : public OrderSubject {
private:
    int id = 0;                 // set by OrderManager when placed
    Customer* customer;         // who ordered
    vector<MenuItem*> items;    // what was ordered

    vector<OrderObserver*> observers;   // who gets told about changes

    // One object per state, plus the current state
    OrderState* placedState;
    OrderState* preparingState;
    OrderState* readyForPickupState;
    OrderState* outForDeliveryState;
    OrderState* deliveredState;
    OrderState* cancelledState;
    OrderState* state;

    // Set by Checkout after payment
    double deliveryFee = 0;
    double total = 0;
    string paymentMethod = "-";
    string deliveryRule = "-";

public:
    Order(Customer* customer, vector<MenuItem*> items);
    ~Order();

    // ---------------- State ----------------

    void next() { state->next(this); }       // move to the next step
    void cancel() { state->cancel(this); }   // cancel, if the state allows it

    // Changes the state and tells the observers. Only states call this.
    void setState(OrderState* newState) {
        state = newState;
        notifyObservers();
    }

    string getStatus() const { return state->getName(); }     // e.g. "PREPARING"
    bool isFinished() const { return state->isFinished(); }   // delivered or cancelled

    // Getters the states use to pick the next state
    OrderState* getPreparingState() { return preparingState; }
    OrderState* getReadyForPickupState() { return readyForPickupState; }
    OrderState* getOutForDeliveryState() { return outForDeliveryState; }
    OrderState* getDeliveredState() { return deliveredState; }
    OrderState* getCancelledState() { return cancelledState; }

    // ---------------- Observer ----------------

    void registerObserver(OrderObserver* o) override;
    void removeObserver(OrderObserver* o) override;
    void notifyObservers() override;

    // ---------------- Data ----------------

    void setId(int newId) { id = newId; }
    // Saves the fee, total, payment method and delivery rule.
    void setCharges(double fee, double newTotal, string method, string rule) {
        deliveryFee = fee;
        total = newTotal;
        paymentMethod = method;
        deliveryRule = rule;
    }

    // Getters
    int getId() const { return id; }
    Customer* getCustomer() const { return customer; }
    const vector<MenuItem*>& getItems() const { return items; }
    double getSubtotal() const;   // sum of item prices
    double getDeliveryFee() const { return deliveryFee; }
    double getTotal() const { return total; }
    string getPaymentMethod() const { return paymentMethod; }
    string getDeliveryRule() const { return deliveryRule; }
};
