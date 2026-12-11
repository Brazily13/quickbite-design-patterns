#pragma once

#include <string>
#include <utility>

#include "menu/MenuItem.h"

namespace quickbite {

/**
 * Shared code for every concrete menu item (avoids repeating fields and getters in 13 classes).
 * Decorator role: base of the CONCRETE COMPONENTS.
 */
class BaseMenuItem : public MenuItem {
public:
    std::string getName() const override        { return name_; }
    std::string getDescription() const override { return name_; }
    double getPrice() const override             { return price_; }

protected:
    BaseMenuItem(std::string name, double price) : name_(std::move(name)), price_(price) {}

private:
    std::string name_;
    double price_;
};

// Concrete Products (Factory Method) and Concrete Components (Decorator): one class per dish.
// Only the factories create these, so the UI never writes std::make_shared<ClassicBurger>().

// ---- Main courses (MainCourseFactory) ----
class ClassicBurger : public BaseMenuItem {
public:
    ClassicBurger() : BaseMenuItem("Classic Burger", 85.00) {}
};

class DoubleBurger : public BaseMenuItem {
public:
    DoubleBurger() : BaseMenuItem("Double Burger", 120.00) {}
};

class MargheritaPizza : public BaseMenuItem {
public:
    MargheritaPizza() : BaseMenuItem("Margherita Pizza", 110.00) {}
};

class PepperoniPizza : public BaseMenuItem {
public:
    PepperoniPizza() : BaseMenuItem("Pepperoni Pizza", 130.00) {}
};

class ChickenShawarma : public BaseMenuItem {
public:
    ChickenShawarma() : BaseMenuItem("Chicken Shawarma", 65.00) {}
};

// ---- Sides (SideFactory) ----
class Fries : public BaseMenuItem {
public:
    Fries() : BaseMenuItem("Fries", 30.00) {}
};

class OnionRings : public BaseMenuItem {
public:
    OnionRings() : BaseMenuItem("Onion Rings", 35.00) {}
};

class GardenSalad : public BaseMenuItem {
public:
    GardenSalad() : BaseMenuItem("Garden Salad", 40.00) {}
};

// ---- Drinks (DrinkFactory) ----
class Soda : public BaseMenuItem {
public:
    Soda() : BaseMenuItem("Soda", 15.00) {}
};

class OrangeJuice : public BaseMenuItem {
public:
    OrangeJuice() : BaseMenuItem("Orange Juice", 25.00) {}
};

class Water : public BaseMenuItem {
public:
    Water() : BaseMenuItem("Water", 10.00) {}
};

// ---- Desserts (DessertFactory) ----
class ChocolateCake : public BaseMenuItem {
public:
    ChocolateCake() : BaseMenuItem("Chocolate Cake", 45.00) {}
};

class Cheesecake : public BaseMenuItem {
public:
    Cheesecake() : BaseMenuItem("Cheesecake", 50.00) {}
};

}  // namespace quickbite
