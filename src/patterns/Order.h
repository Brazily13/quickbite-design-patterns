#pragma once

#include <string>
#include <vector>
using namespace std;

#include "patterns/Customer.h"
#include "patterns/MenuItem.h"
#include "patterns/Observer.h"
#include "patterns/State.h"

// =============================================================================================
// Order: one customer's order. It plays a role in two patterns:
//   State    -> Context           next() and cancel() are passed to the current state
//   Observer -> Concrete Subject  every state change calls notifyObservers()
// =============================================================================================

class Order : public OrderSubject {
private:
    int id = 0;                 // given by OrderManager when the order is placed
    Customer* customer;
    vector<MenuItem*> items;

    // Observer: who wants to hear about this order
    vector<OrderObserver*> observers;

    // State: one object for each state, and the current one
    OrderState* placedState;
    OrderState* preparingState;
    OrderState* readyForPickupState;
    OrderState* outForDeliveryState;
    OrderState* deliveredState;
    OrderState* cancelledState;
    OrderState* state;

    // Filled in by Checkout after a successful payment
    double deliveryFee = 0;
    double total = 0;
    string paymentMethod = "-";
    string deliveryRule = "-";

public:
    Order(Customer* customer, vector<MenuItem*> items);
    ~Order();

    // ---------------- State pattern: delegate to the current state ----------------

    void next() { state->next(this); }       // the state decides what "next" means
    void cancel() { state->cancel(this); }   // the state decides if cancelling is allowed

    void setState(OrderState* newState) {    // called by the states only
        state = newState;
        notifyObservers();                   // every change is announced
    }

    string getStatus() const { return state->getName(); }
    bool isFinished() const { return state->isFinished(); }

    OrderState* getPreparingState() { return preparingState; }
    OrderState* getReadyForPickupState() { return readyForPickupState; }
    OrderState* getOutForDeliveryState() { return outForDeliveryState; }
    OrderState* getDeliveredState() { return deliveredState; }
    OrderState* getCancelledState() { return cancelledState; }

    // ---------------- Observer pattern: subject ----------------

    void registerObserver(OrderObserver* o) override;
    void removeObserver(OrderObserver* o) override;
    void notifyObservers() override;

    // ---------------- Data ----------------

    void setId(int newId) { id = newId; }
    void setCharges(double fee, double newTotal, string method, string rule) {
        deliveryFee = fee;
        total = newTotal;
        paymentMethod = method;
        deliveryRule = rule;
    }

    int getId() const { return id; }
    Customer* getCustomer() const { return customer; }
    const vector<MenuItem*>& getItems() const { return items; }
    double getSubtotal() const;
    double getDeliveryFee() const { return deliveryFee; }
    double getTotal() const { return total; }
    string getPaymentMethod() const { return paymentMethod; }
    string getDeliveryRule() const { return deliveryRule; }
};
