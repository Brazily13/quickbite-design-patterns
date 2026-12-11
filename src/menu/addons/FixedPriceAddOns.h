#pragma once

#include <utility>

#include "menu/addons/FixedPriceAddOn.h"

namespace quickbite {

// Decorator pattern - CONCRETE DECORATORS with a fixed extra price.
// Each one only states its label and price; FixedPriceAddOn does the work.

// ---- Savoury toppings (mains & sides) ----
class ExtraCheese : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Extra Cheese";
    static constexpr double PRICE = 15.00;
    explicit ExtraCheese(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

class Bacon : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Bacon";
    static constexpr double PRICE = 20.00;
    explicit Bacon(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

class ExtraSauce : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Extra Sauce";
    static constexpr double PRICE = 5.00;
    explicit ExtraSauce(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

class Jalapenos : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Jalapenos";
    static constexpr double PRICE = 8.00;
    explicit Jalapenos(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

// ---- Drink extras ----
class ExtraIce : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Extra Ice";
    static constexpr double PRICE = 2.00;
    explicit ExtraIce(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

class LemonSlice : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Lemon Slice";
    static constexpr double PRICE = 3.00;
    explicit LemonSlice(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

class FreshMint : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Fresh Mint";
    static constexpr double PRICE = 4.00;
    explicit FreshMint(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

// ---- Dessert toppings ----
class WhippedCream : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Whipped Cream";
    static constexpr double PRICE = 10.00;
    explicit WhippedCream(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

class ChocolateSauce : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Chocolate Sauce";
    static constexpr double PRICE = 8.00;
    explicit ChocolateSauce(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

class CaramelDrizzle : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Caramel Drizzle";
    static constexpr double PRICE = 8.00;
    explicit CaramelDrizzle(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

class IceCreamScoop : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Ice Cream Scoop";
    static constexpr double PRICE = 20.00;
    explicit IceCreamScoop(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

class Sprinkles : public FixedPriceAddOn {
public:
    static constexpr const char* LABEL = "Sprinkles";
    static constexpr double PRICE = 5.00;
    explicit Sprinkles(MenuItemPtr item) : FixedPriceAddOn(std::move(item), LABEL, PRICE) {}
};

}  // namespace quickbite
