#include "core/OrderManager.h"

#include <stdexcept>
#include <utility>

namespace quickbite {

OrderManager& OrderManager::getInstance() {
    static OrderManager instance;
    return instance;
}

Order& OrderManager::placeOrder(std::unique_ptr<Order> order) {
    if (!order) {
        throw std::invalid_argument("No order to place.");
    }
    order->assignId(nextId_++);
    order->attach(&customerNotifier_);
    order->attach(&kitchenDisplay_);
    order->attach(&driverDispatcher_);
    order->attach(&salesReport_);
    for (const auto& extra : extraObservers_) {
        order->attach(extra.get());
    }
    orders_.push_back(std::move(order));
    Order& placed = *orders_.back();
    placed.notifyObservers();
    return placed;
}

void OrderManager::addGlobalObserver(std::shared_ptr<OrderObserver> observer) {
    if (!observer) return;
    for (const auto& order : orders_) {
        order->attach(observer.get());
    }
    extraObservers_.push_back(std::move(observer));
}

Order* OrderManager::findById(int id) const {
    for (const auto& order : orders_) {
        if (order->getId() == id) return order.get();
    }
    return nullptr;
}

std::vector<Order*> OrderManager::getAllOrders() const {
    std::vector<Order*> result;
    for (const auto& order : orders_) {
        result.push_back(order.get());
    }
    return result;
}

std::vector<Order*> OrderManager::getOrdersFor(const Customer& customer) const {
    std::vector<Order*> result;
    for (const auto& order : orders_) {
        if (&order->getCustomer() == &customer) result.push_back(order.get());
    }
    return result;
}

int OrderManager::countActive() const {
    int count = 0;
    for (const auto& order : orders_) {
        if (!order->isFinished()) count++;
    }
    return count;
}

}  // namespace quickbite
