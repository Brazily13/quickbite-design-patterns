package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: adds Extra Sauce for +5.00. */
public class ExtraSauce extends AddOnDecorator {
    public static final double PRICE = 5.00;

    public ExtraSauce(MenuItem item) {
        super(item);
    }

    @Override
    public String getDescription() {
        return wrapped.getDescription() + " + Extra Sauce";
    }

    @Override
    public double getPrice() {
        return wrapped.getPrice() + PRICE;
    }
}
