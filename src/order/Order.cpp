#include "order/Order.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "core/Customer.h"
#include "order/state/OrderStates.h"

namespace quickbite {

Order::Order(Customer& customer, std::vector<MenuItemPtr> items)
    : customer_(&customer), items_(std::move(items)), state_(std::make_shared<PlacedState>()) {}

// ---------------- State pattern ----------------

void Order::next() {
    std::shared_ptr<OrderState> current = state_;   // keeps the state alive while it runs
    current->next(*this);
}

void Order::cancel() {
    std::shared_ptr<OrderState> current = state_;
    current->cancel(*this);
}

void Order::setState(std::shared_ptr<OrderState> newState) {
    state_ = std::move(newState);
    notifyObservers();
}

// ---------------- Observer pattern ----------------

void Order::attach(OrderObserver* observer) {
    if (observer && std::find(observers_.begin(), observers_.end(), observer) == observers_.end()) {
        observers_.push_back(observer);
    }
}

void Order::detach(OrderObserver* observer) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
}

void Order::notifyObservers() {
    std::vector<OrderObserver*> snapshot = observers_;   // an observer may detach itself
    for (OrderObserver* observer : snapshot) {
        observer->update(*this);
    }
}

// ---------------- Data ----------------

void Order::assignId(int id) {
    if (id_ != 0) {
        throw std::logic_error("Order already has id #" + std::to_string(id_));
    }
    id_ = id;
}

void Order::setCharges(double deliveryFee, double total, const std::string& paymentMethod,
                       const std::string& deliveryRule) {
    deliveryFee_ = deliveryFee;
    total_ = total;
    paymentMethod_ = paymentMethod;
    deliveryRule_ = deliveryRule;
}

double Order::getSubtotal() const {
    double sum = 0;
    for (const MenuItemPtr& item : items_) {
        sum += item->getPrice();
    }
    return sum;
}

}  // namespace quickbite
