#include "patterns/Order.h"

#include <algorithm>

Order::Order(Customer* customer, vector<MenuItem*> items) : customer(customer), items(items) {
    placedState = new PlacedState();
    preparingState = new PreparingState();
    readyForPickupState = new ReadyForPickupState();
    outForDeliveryState = new OutForDeliveryState();
    deliveredState = new DeliveredState();
    cancelledState = new CancelledState();
    state = placedState;   // every order starts as PLACED
}

// Orders live in OrderManager until the program ends, so they never delete their items:
// a checkout that fails can simply leave the items in the customer's cart.
Order::~Order() {
    delete placedState;
    delete preparingState;
    delete readyForPickupState;
    delete outForDeliveryState;
    delete deliveredState;
    delete cancelledState;
}

// ---------------- Observer pattern ----------------

void Order::registerObserver(OrderObserver* o) {
    observers.push_back(o);
}

void Order::removeObserver(OrderObserver* o) {
    observers.erase(remove(observers.begin(), observers.end(), o), observers.end());
}

void Order::notifyObservers() {
    for (OrderObserver* o : observers) {
        o->update(this);
    }
}

// ---------------- Data ----------------

double Order::getSubtotal() const {
    double sum = 0;
    for (MenuItem* item : items) sum += item->getPrice();
    return sum;
}
