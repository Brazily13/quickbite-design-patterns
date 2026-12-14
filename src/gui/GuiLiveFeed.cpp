#include "gui/GuiLiveFeed.h"

#include <algorithm>

#include "patterns/Order.h"
#include "util/Format.h"

namespace quickbite {
namespace gui {

// Replaces this order's line with its new status.
void GuiLiveFeed::update(Order* order) {
    // Remove the old line for this order
    int id = order->getId();
    entries_.erase(std::remove_if(entries_.begin(), entries_.end(),
                                  [id](const Entry& entry) { return entry.orderId == id; }),
                   entries_.end());
    // Add the new line at the end (the panel shows it first)
    entries_.push_back(Entry{clockTime("%H:%M:%S"), id, order->getCustomer()->getName(), order->getStatus()});
}

}  // namespace gui
}  // namespace quickbite
