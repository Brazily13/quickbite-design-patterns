#include "gui/GuiLiveFeed.h"

#include <algorithm>

#include "core/Customer.h"
#include "order/Order.h"
#include "util/Format.h"

namespace quickbite {
namespace gui {

void GuiLiveFeed::update(Order& order) {
    // Drop this order's old line, so only its newest status is shown...
    int id = order.getId();
    entries_.erase(std::remove_if(entries_.begin(), entries_.end(),
                                  [id](const Entry& entry) { return entry.orderId == id; }),
                   entries_.end());
    // ...and add the new one at the end (the panel shows the end first).
    entries_.push_back(Entry{clockTime("%H:%M:%S"), id, order.getCustomer().getName(), order.getStatus()});
}

}  // namespace gui
}  // namespace quickbite
