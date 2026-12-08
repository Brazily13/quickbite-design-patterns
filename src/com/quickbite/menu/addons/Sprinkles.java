package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Sprinkles, +5.00 (desserts). */
public class Sprinkles extends FixedPriceAddOn {
    public static final String LABEL = "Sprinkles";
    public static final double PRICE = 5.00;

    public Sprinkles(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
