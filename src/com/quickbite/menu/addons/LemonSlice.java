package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Lemon Slice, +3.00 (drinks). */
public class LemonSlice extends FixedPriceAddOn {
    public static final String LABEL = "Lemon Slice";
    public static final double PRICE = 3.00;

    public LemonSlice(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
