#pragma once

#include <string>

#include "menu/MenuItem.h"

namespace quickbite {

/**
 * Every add-on the restaurant offers. applyTo() knows which decorator to wrap with, so the UI
 * only says "apply this add-on" and never creates decorators itself.
 * Which add-ons a customer is offered depends on the category: see MenuCategoryFactory::getAddOns().
 * New add-on = one decorator class + one value here + one case in AddOn.cpp + list it in the
 * categories where it fits.
 */
enum class AddOn {
    // savoury toppings (mains & sides)
    EXTRA_CHEESE, BACON, EXTRA_SAUCE, JALAPENOS,
    // drink extras
    EXTRA_ICE, LEMON_SLICE, FRESH_MINT,
    // dessert toppings
    WHIPPED_CREAM, CHOCOLATE_SAUCE, CARAMEL_DRIZZLE, ICE_CREAM_SCOOP, SPRINKLES,
    // size (mains, sides & drinks)
    LARGE_SIZE
};

/** Name shown to the customer, e.g. "Extra Cheese". */
std::string getLabel(AddOn addOn);

/** Price shown next to the name, e.g. "+15.00" or "x1.30". */
std::string getPriceText(AddOn addOn);

/** Wraps the item in this add-on's decorator and returns the decorated item. */
MenuItemPtr applyTo(AddOn addOn, MenuItemPtr item);

}  // namespace quickbite
