#include "console/LiveFeedObserver.h"

#include <string>

#include "console/ConsoleUtils.h"
#include "core/Customer.h"
#include "order/Order.h"

namespace quickbite {
namespace console {

void LiveFeedObserver::update(Order& order) {
    live("Order #" + std::to_string(order.getId()) + " (" + order.getCustomer().getName() + ") is now "
         + order.getStatus());
}

}  // namespace console
}  // namespace quickbite
