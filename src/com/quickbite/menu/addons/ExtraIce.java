package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Extra Ice, +2.00 (drinks). */
public class ExtraIce extends FixedPriceAddOn {
    public static final String LABEL = "Extra Ice";
    public static final double PRICE = 2.00;

    public ExtraIce(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
