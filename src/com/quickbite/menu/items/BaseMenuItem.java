package com.quickbite.menu.items;

import com.quickbite.menu.MenuItem;

/**
 * Shared code for every concrete menu item (avoids duplicating fields/getters in 13 classes).
 * Decorator role: base of the CONCRETE COMPONENTS.
 */
public abstract class BaseMenuItem implements MenuItem {
    private final String name;
    private final double price;

    protected BaseMenuItem(String name, double price) {
        this.name = name;
        this.price = price;
    }

    @Override public String getName()        { return name; }
    @Override public String getDescription() { return name; }
    @Override public double getPrice()       { return price; }
}
