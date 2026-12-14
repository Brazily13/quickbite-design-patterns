#pragma once

#include <string>
using namespace std;

// =============================================================================================
// MenuItem: anything a customer can order.
// Factory Method -> Product (factories return a MenuItem*).
// Decorator      -> Component (toppings wrap a MenuItem and are MenuItems too).
// =============================================================================================

// Base interface for all dishes and toppings.
class MenuItem {
public:
    virtual string getName() const = 0;          // dish name, e.g. "Classic Burger"
    virtual string getDescription() const = 0;   // name plus toppings, e.g. "Classic Burger + Bacon"
    virtual double getPrice() const = 0;         // full price
    virtual ~MenuItem() = default;
};

// A plain dish with a name and price. All real dishes extend it.
class Dish : public MenuItem {
protected:
    string name = "Unknown Dish";
    double price = 0;

public:
    string getName() const override { return name; }
    string getDescription() const override { return name; }
    double getPrice() const override { return price; }
};
