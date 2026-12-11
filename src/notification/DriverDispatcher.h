#pragma once

#include <vector>

#include "notification/OrderObserver.h"

namespace quickbite {

/**
 * Observer pattern - CONCRETE OBSERVER: keeps the drivers' pickup list up to date.
 * An order is on the list while it is READY_FOR_PICKUP or OUT_FOR_DELIVERY.
 */
class DriverDispatcher : public OrderObserver {
public:
    void update(Order& order) override;

    /** A copy of the pickup list, oldest order first. */
    std::vector<Order*> getPickups() const { return pickups_; }

private:
    std::vector<Order*> pickups_;
};

}  // namespace quickbite
