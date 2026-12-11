#pragma once

#include "notification/OrderObserver.h"

namespace quickbite {
namespace console {

/**
 * Observer pattern - CONCRETE OBSERVER living in the UI layer: prints every status change as it
 * happens. It was added without changing Order at all, which shows how open the design is.
 */
class LiveFeedObserver : public OrderObserver {
public:
    void update(Order& order) override;
};

}  // namespace console
}  // namespace quickbite
