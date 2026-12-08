package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Ice Cream Scoop, +20.00 (desserts). */
public class IceCreamScoop extends FixedPriceAddOn {
    public static final String LABEL = "Ice Cream Scoop";
    public static final double PRICE = 20.00;

    public IceCreamScoop(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
