#include "notification/KitchenDisplay.h"

#include <algorithm>

#include "order/Order.h"
#include "order/state/OrderStates.h"

namespace quickbite {

void KitchenDisplay::update(Order& order) {
    bool belongsHere = order.isIn<PlacedState>() || order.isIn<PreparingState>();
    auto found = std::find(queue_.begin(), queue_.end(), &order);
    if (belongsHere && found == queue_.end()) {
        queue_.push_back(&order);
    } else if (!belongsHere && found != queue_.end()) {
        queue_.erase(found);
    }
}

}  // namespace quickbite
