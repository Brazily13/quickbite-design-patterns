#pragma once

#include "notification/OrderObserver.h"

namespace quickbite {

/** Observer pattern - SUBJECT interface. */
class OrderSubject {
public:
    virtual ~OrderSubject() = default;
    virtual void attach(OrderObserver* observer) = 0;
    virtual void detach(OrderObserver* observer) = 0;
    virtual void notifyObservers() = 0;
};

}  // namespace quickbite
