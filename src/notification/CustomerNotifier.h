#pragma once

#include <string>

#include "notification/OrderObserver.h"

namespace quickbite {

/** Observer pattern - CONCRETE OBSERVER: writes a friendly message into the customer's inbox. */
class CustomerNotifier : public OrderObserver {
public:
    void update(Order& order) override;

private:
    static std::string messageFor(const Order& order);
};

}  // namespace quickbite
