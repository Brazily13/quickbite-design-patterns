package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Extra Sauce, +5.00 (mains & sides). */
public class ExtraSauce extends FixedPriceAddOn {
    public static final String LABEL = "Extra Sauce";
    public static final double PRICE = 5.00;

    public ExtraSauce(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
