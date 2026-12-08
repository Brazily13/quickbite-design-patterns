package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Bacon, +20.00 (mains & sides). */
public class Bacon extends FixedPriceAddOn {
    public static final String LABEL = "Bacon";
    public static final double PRICE = 20.00;

    public Bacon(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
