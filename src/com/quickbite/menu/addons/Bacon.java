package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: adds Bacon for +20.00. */
public class Bacon extends AddOnDecorator {
    public static final double PRICE = 20.00;

    public Bacon(MenuItem item) {
        super(item);
    }

    @Override
    public String getDescription() {
        return wrapped.getDescription() + " + Bacon";
    }

    @Override
    public double getPrice() {
        return wrapped.getPrice() + PRICE;
    }
}
