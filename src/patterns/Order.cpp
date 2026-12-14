#include "patterns/Order.h"

#include <algorithm>

// Makes all state objects and starts as PLACED.
Order::Order(Customer* customer, vector<MenuItem*> items) : customer(customer), items(items) {
    placedState = new PlacedState();
    preparingState = new PreparingState();
    readyForPickupState = new ReadyForPickupState();
    outForDeliveryState = new OutForDeliveryState();
    deliveredState = new DeliveredState();
    cancelledState = new CancelledState();
    state = placedState;
}

// Deletes the states only. Items are not deleted, so a failed checkout can keep them in the cart.
Order::~Order() {
    delete placedState;
    delete preparingState;
    delete readyForPickupState;
    delete outForDeliveryState;
    delete deliveredState;
    delete cancelledState;
}

// ---------------- Observer ----------------

// Adds an observer.
void Order::registerObserver(OrderObserver* o) {
    observers.push_back(o);
}

// Removes an observer.
void Order::removeObserver(OrderObserver* o) {
    observers.erase(remove(observers.begin(), observers.end(), o), observers.end());
}

// Tells every observer that this order changed.
void Order::notifyObservers() {
    for (OrderObserver* o : observers) {
        o->update(this);
    }
}

// ---------------- Data ----------------

// Adds up the item prices.
double Order::getSubtotal() const {
    double sum = 0;
    for (MenuItem* item : items) sum += item->getPrice();
    return sum;
}
