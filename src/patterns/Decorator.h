#pragma once

#include <string>
using namespace std;

#include "patterns/MenuItem.h"

// =============================================================================================
// DECORATOR PATTERN (Decorator lab, Starbuzz Coffee)
// Component: MenuItem. Concrete Components: dishes in FactoryMethod.h.
// Decorator: ToppingDecorator. Concrete Decorators: ExtraCheese, Bacon, ..., LargeSize.
// Use: add toppings to a dish. Each topping wraps the item and adds to its price.
// Example: new Bacon(new ExtraCheese(new ClassicBurger()))  ->  85 + 15 + 20 = 120
// =============================================================================================

// ---------------- Decorator ----------------

// Base class for toppings. It wraps another MenuItem.
class ToppingDecorator : public MenuItem {
protected:
    MenuItem* item;   // the item inside

public:
    ToppingDecorator(MenuItem* item) : item(item) {}

    // Keeps the dish name, so the dish's picture still matches.
    string getName() const override { return item->getName(); }

    // Deletes the wrapped item too.
    ~ToppingDecorator() override { delete item; }
};

// Each topping below adds its name to the description and its cost to the price.

// ---------------- Concrete Decorators: savoury toppings (mains and sides) ----------------

class ExtraCheese : public ToppingDecorator {
public:
    ExtraCheese(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Extra Cheese"; }
    double getPrice() const override { return item->getPrice() + 15.00; }
};

class Bacon : public ToppingDecorator {
public:
    Bacon(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Bacon"; }
    double getPrice() const override { return item->getPrice() + 20.00; }
};

class ExtraSauce : public ToppingDecorator {
public:
    ExtraSauce(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Extra Sauce"; }
    double getPrice() const override { return item->getPrice() + 5.00; }
};

class Jalapenos : public ToppingDecorator {
public:
    Jalapenos(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Jalapenos"; }
    double getPrice() const override { return item->getPrice() + 8.00; }
};

// ---------------- Concrete Decorators: drink extras ----------------

class ExtraIce : public ToppingDecorator {
public:
    ExtraIce(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Extra Ice"; }
    double getPrice() const override { return item->getPrice() + 2.00; }
};

class LemonSlice : public ToppingDecorator {
public:
    LemonSlice(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Lemon Slice"; }
    double getPrice() const override { return item->getPrice() + 3.00; }
};

class FreshMint : public ToppingDecorator {
public:
    FreshMint(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Fresh Mint"; }
    double getPrice() const override { return item->getPrice() + 4.00; }
};

// ---------------- Concrete Decorators: dessert toppings ----------------

class WhippedCream : public ToppingDecorator {
public:
    WhippedCream(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Whipped Cream"; }
    double getPrice() const override { return item->getPrice() + 10.00; }
};

class ChocolateSauce : public ToppingDecorator {
public:
    ChocolateSauce(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Chocolate Sauce"; }
    double getPrice() const override { return item->getPrice() + 8.00; }
};

class CaramelDrizzle : public ToppingDecorator {
public:
    CaramelDrizzle(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Caramel Drizzle"; }
    double getPrice() const override { return item->getPrice() + 8.00; }
};

class IceCreamScoop : public ToppingDecorator {
public:
    IceCreamScoop(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Ice Cream Scoop"; }
    double getPrice() const override { return item->getPrice() + 20.00; }
};

class Sprinkles : public ToppingDecorator {
public:
    Sprinkles(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " + Sprinkles"; }
    double getPrice() const override { return item->getPrice() + 5.00; }
};

// ---------------- Concrete Decorator: size ----------------

// Multiplies the price by 1.3. It also scales toppings added before it.
class LargeSize : public ToppingDecorator {
public:
    LargeSize(MenuItem* item) : ToppingDecorator(item) {}
    string getDescription() const override { return item->getDescription() + " (Large)"; }
    double getPrice() const override { return item->getPrice() * 1.30; }
};

// ---------------- Helper for the screens (Simple Factory) ----------------

// Turns a topping name into the right decorator.
class ToppingFactory {
public:
    // Wraps the item in the named topping.
    static MenuItem* addTopping(const string& name, MenuItem* item) {
        if (name == "Extra Cheese") return new ExtraCheese(item);
        else if (name == "Bacon") return new Bacon(item);
        else if (name == "Extra Sauce") return new ExtraSauce(item);
        else if (name == "Jalapenos") return new Jalapenos(item);
        else if (name == "Extra Ice") return new ExtraIce(item);
        else if (name == "Lemon Slice") return new LemonSlice(item);
        else if (name == "Fresh Mint") return new FreshMint(item);
        else if (name == "Whipped Cream") return new WhippedCream(item);
        else if (name == "Chocolate Sauce") return new ChocolateSauce(item);
        else if (name == "Caramel Drizzle") return new CaramelDrizzle(item);
        else if (name == "Ice Cream Scoop") return new IceCreamScoop(item);
        else if (name == "Sprinkles") return new Sprinkles(item);
        else if (name == "Large Size") return new LargeSize(item);
        return item;   // unknown name: nothing is added
    }

    // Price text shown next to the topping, e.g. "+15.00".
    static string getPriceText(const string& name) {
        if (name == "Extra Cheese") return "+15.00";
        else if (name == "Bacon") return "+20.00";
        else if (name == "Extra Sauce") return "+5.00";
        else if (name == "Jalapenos") return "+8.00";
        else if (name == "Extra Ice") return "+2.00";
        else if (name == "Lemon Slice") return "+3.00";
        else if (name == "Fresh Mint") return "+4.00";
        else if (name == "Whipped Cream") return "+10.00";
        else if (name == "Chocolate Sauce") return "+8.00";
        else if (name == "Caramel Drizzle") return "+8.00";
        else if (name == "Ice Cream Scoop") return "+20.00";
        else if (name == "Sprinkles") return "+5.00";
        else if (name == "Large Size") return "x1.30";
        return "";
    }
};
