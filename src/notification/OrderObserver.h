#pragma once

namespace quickbite {

class Order;

/** Observer pattern - OBSERVER interface. Called every time an order changes state. */
class OrderObserver {
public:
    virtual ~OrderObserver() = default;
    virtual void update(Order& order) = 0;
};

}  // namespace quickbite
