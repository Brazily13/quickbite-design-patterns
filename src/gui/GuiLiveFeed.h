#pragma once

#include <string>
#include <vector>

#include "patterns/Observer.h"

namespace quickbite {
namespace gui {

/**
 * Observer: keeps the latest status of each order for the "Live feed" panel.
 * Each order has one line, which is replaced when the order changes.
 */
class GuiLiveFeed : public OrderObserver {
public:
    // One line in the feed.
    struct Entry {
        std::string time;       // "14:05:09", when the order last changed
        int orderId;
        std::string customer;
        std::string status;     // the order's current status only
    };

    /** Called by an order when its status changes. */
    void update(Order* order) override;

    /** One entry per order, the most recently changed order last. */
    const std::vector<Entry>& getEntries() const { return entries_; }

private:
    std::vector<Entry> entries_;
};

}  // namespace gui
}  // namespace quickbite
