#include "order/Cart.h"

#include <stdexcept>
#include <utility>

namespace quickbite {

void Cart::add(MenuItemPtr item) {
    items_.push_back(std::move(item));
}

MenuItemPtr Cart::remove(std::size_t index) {
    if (index >= items_.size()) {
        throw std::out_of_range("There is no item number " + std::to_string(index + 1) + " in the cart.");
    }
    MenuItemPtr removed = items_[index];
    items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
    return removed;
}

void Cart::clear() {
    items_.clear();
}

bool Cart::isEmpty() const {
    return items_.empty();
}

std::size_t Cart::size() const {
    return items_.size();
}

double Cart::getSubtotal() const {
    double sum = 0;
    for (const MenuItemPtr& item : items_) {
        sum += item->getPrice();
    }
    return sum;
}

}  // namespace quickbite
