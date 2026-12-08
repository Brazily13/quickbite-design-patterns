package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Fresh Mint, +4.00 (drinks). */
public class FreshMint extends FixedPriceAddOn {
    public static final String LABEL = "Fresh Mint";
    public static final double PRICE = 4.00;

    public FreshMint(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
