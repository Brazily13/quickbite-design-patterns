#pragma once

#include <string>
#include <utility>

#include "menu/addons/AddOnDecorator.h"

namespace quickbite {

/**
 * Decorator pattern - shared base for add-ons that add their name and a fixed price.
 *
 * Twelve add-ons behave the same way, so that logic lives here once and each concrete add-on
 * only passes its label and price to this constructor (no duplicated getDescription/getPrice).
 */
class FixedPriceAddOn : public AddOnDecorator {
public:
    std::string getDescription() const override {
        return wrapped_->getDescription() + " + " + label_;
    }

    double getPrice() const override {
        return wrapped_->getPrice() + extraPrice_;
    }

protected:
    FixedPriceAddOn(MenuItemPtr wrapped, std::string label, double extraPrice)
        : AddOnDecorator(std::move(wrapped)), label_(std::move(label)), extraPrice_(extraPrice) {}

private:
    std::string label_;
    double extraPrice_;
};

}  // namespace quickbite
