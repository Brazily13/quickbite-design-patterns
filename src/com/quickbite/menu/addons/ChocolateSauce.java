package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Chocolate Sauce, +8.00 (desserts). */
public class ChocolateSauce extends FixedPriceAddOn {
    public static final String LABEL = "Chocolate Sauce";
    public static final double PRICE = 8.00;

    public ChocolateSauce(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
