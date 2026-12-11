#pragma once

#include <stdexcept>
#include <string>
#include <utility>

#include "menu/MenuItem.h"

namespace quickbite {

/**
 * Decorator pattern - DECORATOR.
 *
 * Is a MenuItem AND holds a MenuItem. By default it forwards every call to the wrapped item;
 * concrete add-ons override what they change (description and price).
 */
class AddOnDecorator : public MenuItem {
public:
    std::string getName() const override        { return wrapped_->getName(); }
    std::string getDescription() const override { return wrapped_->getDescription(); }
    double getPrice() const override             { return wrapped_->getPrice(); }

protected:
    explicit AddOnDecorator(MenuItemPtr wrapped) : wrapped_(std::move(wrapped)) {
        if (!wrapped_) {
            throw std::invalid_argument("An add-on needs an item to wrap.");
        }
    }

    const MenuItemPtr wrapped_;
};

}  // namespace quickbite
