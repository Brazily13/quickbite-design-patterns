#include "gui/GuiLiveFeed.h"

#include "core/Customer.h"
#include "order/Order.h"
#include "util/Format.h"

namespace quickbite {
namespace gui {

void GuiLiveFeed::update(Order& order) {
    entries_.push_back(Entry{clockTime("%H:%M:%S"), order.getId(), order.getCustomer().getName(), order.getStatus()});
}

}  // namespace gui
}  // namespace quickbite
