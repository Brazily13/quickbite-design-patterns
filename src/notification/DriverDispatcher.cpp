#include "notification/DriverDispatcher.h"

#include <algorithm>

#include "order/Order.h"
#include "order/state/OrderStates.h"

namespace quickbite {

void DriverDispatcher::update(Order& order) {
    bool belongsHere = order.isIn<ReadyForPickupState>() || order.isIn<OutForDeliveryState>();
    auto found = std::find(pickups_.begin(), pickups_.end(), &order);
    if (belongsHere && found == pickups_.end()) {
        pickups_.push_back(&order);
    } else if (!belongsHere && found != pickups_.end()) {
        pickups_.erase(found);
    }
}

}  // namespace quickbite
