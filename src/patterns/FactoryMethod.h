#pragma once

#include <cctype>
#include <string>
#include <vector>
using namespace std;

#include "patterns/MenuItem.h"

// =============================================================================================
// FACTORY METHOD PATTERN  (same idea as PizzaStore in the Factory lab)
//
//   Product           MenuItem
//   Concrete Products ClassicBurger, Fries, Soda, ChocolateCake, ...
//   Creator           MenuFactory        orderItem() is the fixed workflow,
//                                        createItem() is the factory method (pure virtual)
//   Concrete Creators MainCourseFactory, SideFactory, DrinkFactory, DessertFactory
//
// The screens never write "new ClassicBurger()". They ask a factory: mains.orderItem("B1").
// =============================================================================================

// ---------------- Concrete Products: one class per dish ----------------

// Main courses
class ClassicBurger : public Dish {
public:
    ClassicBurger() { name = "Classic Burger"; price = 85.00; }
};

class DoubleBurger : public Dish {
public:
    DoubleBurger() { name = "Double Burger"; price = 120.00; }
};

class MargheritaPizza : public Dish {
public:
    MargheritaPizza() { name = "Margherita Pizza"; price = 110.00; }
};

class PepperoniPizza : public Dish {
public:
    PepperoniPizza() { name = "Pepperoni Pizza"; price = 130.00; }
};

class ChickenShawarma : public Dish {
public:
    ChickenShawarma() { name = "Chicken Shawarma"; price = 65.00; }
};

// Sides
class Fries : public Dish {
public:
    Fries() { name = "Fries"; price = 30.00; }
};

class OnionRings : public Dish {
public:
    OnionRings() { name = "Onion Rings"; price = 35.00; }
};

class GardenSalad : public Dish {
public:
    GardenSalad() { name = "Garden Salad"; price = 40.00; }
};

// Drinks
class Soda : public Dish {
public:
    Soda() { name = "Soda"; price = 15.00; }
};

class OrangeJuice : public Dish {
public:
    OrangeJuice() { name = "Orange Juice"; price = 25.00; }
};

class Water : public Dish {
public:
    Water() { name = "Water"; price = 10.00; }
};

// Desserts
class ChocolateCake : public Dish {
public:
    ChocolateCake() { name = "Chocolate Cake"; price = 45.00; }
};

class Cheesecake : public Dish {
public:
    Cheesecake() { name = "Cheesecake"; price = 50.00; }
};

// ---------------- Creator ----------------

class MenuFactory {
public:
    // The fixed workflow (like orderPizza): clean the code, then let the subclass create the dish.
    // Returns nullptr if the code is unknown.
    MenuItem* orderItem(string code) const {
        for (char& c : code) {
            c = (char)toupper((unsigned char)c);   // "b1" -> "B1"
        }
        return createItem(code);
    }

    virtual string getCategoryName() const = 0;
    virtual vector<string> getItemCodes() const = 0;
    virtual vector<string> getToppings() const = 0;   // the toppings that fit this category
    virtual ~MenuFactory() = default;

protected:
    // Factory Method
    virtual MenuItem* createItem(const string& code) const = 0;
};

// ---------------- Concrete Creators ----------------

class MainCourseFactory : public MenuFactory {
public:
    string getCategoryName() const override { return "Main Courses"; }
    vector<string> getItemCodes() const override { return {"B1", "B2", "P1", "P2", "S1"}; }
    vector<string> getToppings() const override {
        return {"Extra Cheese", "Bacon", "Extra Sauce", "Jalapenos", "Large Size"};
    }

protected:
    MenuItem* createItem(const string& code) const override {
        if (code == "B1") return new ClassicBurger();
        else if (code == "B2") return new DoubleBurger();
        else if (code == "P1") return new MargheritaPizza();
        else if (code == "P2") return new PepperoniPizza();
        else if (code == "S1") return new ChickenShawarma();
        return nullptr;
    }
};

class SideFactory : public MenuFactory {
public:
    string getCategoryName() const override { return "Sides"; }
    vector<string> getItemCodes() const override { return {"F1", "F2", "F3"}; }
    vector<string> getToppings() const override {
        return {"Extra Cheese", "Bacon", "Extra Sauce", "Jalapenos", "Large Size"};
    }

protected:
    MenuItem* createItem(const string& code) const override {
        if (code == "F1") return new Fries();
        else if (code == "F2") return new OnionRings();
        else if (code == "F3") return new GardenSalad();
        return nullptr;
    }
};

class DrinkFactory : public MenuFactory {
public:
    string getCategoryName() const override { return "Drinks"; }
    vector<string> getItemCodes() const override { return {"D1", "D2", "D3"}; }
    vector<string> getToppings() const override {
        return {"Extra Ice", "Lemon Slice", "Fresh Mint", "Large Size"};
    }

protected:
    MenuItem* createItem(const string& code) const override {
        if (code == "D1") return new Soda();
        else if (code == "D2") return new OrangeJuice();
        else if (code == "D3") return new Water();
        return nullptr;
    }
};

class DessertFactory : public MenuFactory {
public:
    string getCategoryName() const override { return "Desserts"; }
    vector<string> getItemCodes() const override { return {"K1", "K2"}; }
    vector<string> getToppings() const override {
        return {"Whipped Cream", "Chocolate Sauce", "Caramel Drizzle", "Ice Cream Scoop", "Sprinkles"};
    }

protected:
    MenuItem* createItem(const string& code) const override {
        if (code == "K1") return new ChocolateCake();
        else if (code == "K2") return new Cheesecake();
        return nullptr;
    }
};
