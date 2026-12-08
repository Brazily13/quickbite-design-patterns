package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/**
 * Decorator pattern - CONCRETE DECORATOR: multiplies the price of everything it wraps.
 * Wrapping order matters: Large(Cheese(Burger)) also enlarges the cheese.
 */
public class LargeSize extends AddOnDecorator {
    public static final String LABEL = "Large Size";
    public static final double MULTIPLIER = 1.30;

    public LargeSize(MenuItem item) {
        super(item);
    }

    @Override
    public String getDescription() {
        return wrapped.getDescription() + " (Large)";
    }

    @Override
    public double getPrice() {
        return wrapped.getPrice() * MULTIPLIER;
    }
}
