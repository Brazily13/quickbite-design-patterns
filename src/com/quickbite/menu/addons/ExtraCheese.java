package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Extra Cheese, +15.00 (mains & sides). */
public class ExtraCheese extends FixedPriceAddOn {
    public static final String LABEL = "Extra Cheese";
    public static final double PRICE = 15.00;

    public ExtraCheese(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
