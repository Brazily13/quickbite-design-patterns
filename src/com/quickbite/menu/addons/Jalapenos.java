package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Jalapenos, +8.00 (mains & sides). */
public class Jalapenos extends FixedPriceAddOn {
    public static final String LABEL = "Jalapenos";
    public static final double PRICE = 8.00;

    public Jalapenos(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
