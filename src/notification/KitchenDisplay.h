#pragma once

#include <vector>

#include "notification/OrderObserver.h"

namespace quickbite {

/**
 * Observer pattern - CONCRETE OBSERVER: keeps the kitchen's queue up to date.
 * An order is in the queue while it is PLACED or PREPARING.
 */
class KitchenDisplay : public OrderObserver {
public:
    void update(Order& order) override;

    /** A copy of the queue, oldest order first. */
    std::vector<Order*> getQueue() const { return queue_; }

private:
    std::vector<Order*> queue_;
};

}  // namespace quickbite
