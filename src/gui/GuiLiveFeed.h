#pragma once

#include <string>
#include <vector>

#include "notification/OrderObserver.h"

namespace quickbite {
namespace gui {

/**
 * Observer pattern - CONCRETE OBSERVER for the window version: records every status change so the
 * "Live feed" panel can show it. Like the console LiveFeedObserver, it was added without changing
 * Order or any other pattern class.
 */
class GuiLiveFeed : public OrderObserver {
public:
    struct Entry {
        std::string time;       // "14:05:09"
        int orderId;
        std::string customer;
        std::string status;
    };

    void update(Order& order) override;

    /** Oldest first. */
    const std::vector<Entry>& getEntries() const { return entries_; }

private:
    std::vector<Entry> entries_;
};

}  // namespace gui
}  // namespace quickbite
