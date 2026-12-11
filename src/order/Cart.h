#pragma once

#include <cstddef>
#include <vector>

#include "menu/MenuItem.h"

namespace quickbite {

/** Items a customer has chosen but not ordered yet. */
class Cart {
public:
    void add(MenuItemPtr item);
    /** Removes and returns the item at index (0-based). Throws std::out_of_range if there is none. */
    MenuItemPtr remove(std::size_t index);
    void clear();
    bool isEmpty() const;
    std::size_t size() const;

    const std::vector<MenuItemPtr>& getItems() const { return items_; }
    double getSubtotal() const;

private:
    std::vector<MenuItemPtr> items_;
};

}  // namespace quickbite
