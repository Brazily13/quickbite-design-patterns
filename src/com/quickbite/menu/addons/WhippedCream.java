package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Whipped Cream, +10.00 (desserts). */
public class WhippedCream extends FixedPriceAddOn {
    public static final String LABEL = "Whipped Cream";
    public static final double PRICE = 10.00;

    public WhippedCream(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
