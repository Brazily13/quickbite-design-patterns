package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: adds Extra Cheese for +15.00. */
public class ExtraCheese extends AddOnDecorator {
    public static final double PRICE = 15.00;

    public ExtraCheese(MenuItem item) {
        super(item);
    }

    @Override
    public String getDescription() {
        return wrapped.getDescription() + " + Extra Cheese";
    }

    @Override
    public double getPrice() {
        return wrapped.getPrice() + PRICE;
    }
}
