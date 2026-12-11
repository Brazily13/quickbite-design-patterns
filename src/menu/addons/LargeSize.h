#pragma once

#include <string>
#include <utility>

#include "menu/addons/AddOnDecorator.h"

namespace quickbite {

/**
 * Decorator pattern - CONCRETE DECORATOR: multiplies the price of everything it wraps.
 * Wrapping order matters: Large(Cheese(Burger)) also enlarges the cheese.
 */
class LargeSize : public AddOnDecorator {
public:
    static constexpr const char* LABEL = "Large Size";
    static constexpr double MULTIPLIER = 1.30;

    explicit LargeSize(MenuItemPtr item) : AddOnDecorator(std::move(item)) {}

    std::string getDescription() const override {
        return wrapped_->getDescription() + " (Large)";
    }

    double getPrice() const override {
        return wrapped_->getPrice() * MULTIPLIER;
    }
};

}  // namespace quickbite
