#pragma once

#include <string>
using namespace std;

// =============================================================================================
// MenuItem: anything a customer can order.
//
// It plays a role in two patterns:
//   Factory Method -> Product    (the factories return a MenuItem*)
//   Decorator      -> Component  (toppings wrap a MenuItem and are MenuItems themselves)
// =============================================================================================

// Product / Component
class MenuItem {
public:
    virtual string getName() const = 0;          // "Classic Burger" (toppings keep the dish name)
    virtual string getDescription() const = 0;   // "Classic Burger + Extra Cheese + Bacon"
    virtual double getPrice() const = 0;
    virtual ~MenuItem() = default;
};

// A plain dish with a name and a price. Every concrete dish extends it
// (like Beverage + DarkRoast in the Decorator lab).
class Dish : public MenuItem {
protected:
    string name = "Unknown Dish";
    double price = 0;

public:
    string getName() const override { return name; }
    string getDescription() const override { return name; }
    double getPrice() const override { return price; }
};
