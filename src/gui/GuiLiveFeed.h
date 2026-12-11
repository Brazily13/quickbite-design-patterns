#pragma once

#include <string>
#include <vector>

#include "notification/OrderObserver.h"

namespace quickbite {
namespace gui {

/**
 * Observer pattern - CONCRETE OBSERVER for the window version: keeps the latest status of every
 * order for the "Live feed" panel. When an order changes, its one line is updated and moves to the
 * top, so the feed never repeats old steps. Like the console LiveFeedObserver, it was added without
 * changing Order or any other pattern class.
 */
class GuiLiveFeed : public OrderObserver {
public:
    struct Entry {
        std::string time;       // "14:05:09", when the order last changed
        int orderId;
        std::string customer;
        std::string status;     // the order's current status only
    };

    void update(Order& order) override;

    /** One entry per order, the most recently changed order last. */
    const std::vector<Entry>& getEntries() const { return entries_; }

private:
    std::vector<Entry> entries_;
};

}  // namespace gui
}  // namespace quickbite
