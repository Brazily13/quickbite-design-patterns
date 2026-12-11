#pragma once

#include <memory>
#include <string>

namespace quickbite {

/**
 * Something a customer can order.
 *
 * Pattern roles:
 *  - Factory Method: the PRODUCT interface (factories return MenuItem).
 *  - Decorator:      the COMPONENT interface (add-ons wrap a MenuItem and are MenuItems themselves).
 */
class MenuItem {
public:
    virtual ~MenuItem() = default;

    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;
    virtual double getPrice() const = 0;
};

/**
 * Menu items never change after they are created, so a cart, an order and a decorator can all
 * point at the same item safely. shared_ptr frees it when the last of them is gone.
 */
using MenuItemPtr = std::shared_ptr<const MenuItem>;

}  // namespace quickbite
