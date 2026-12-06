package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: adds Jalapenos for +8.00. */
public class Jalapenos extends AddOnDecorator {
    public static final double PRICE = 8.00;

    public Jalapenos(MenuItem item) {
        super(item);
    }

    @Override
    public String getDescription() {
        return wrapped.getDescription() + " + Jalapenos";
    }

    @Override
    public double getPrice() {
        return wrapped.getPrice() + PRICE;
    }
}
