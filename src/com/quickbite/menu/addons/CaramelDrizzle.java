package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/** Decorator pattern - CONCRETE DECORATOR: Caramel Drizzle, +8.00 (desserts). */
public class CaramelDrizzle extends FixedPriceAddOn {
    public static final String LABEL = "Caramel Drizzle";
    public static final double PRICE = 8.00;

    public CaramelDrizzle(MenuItem item) {
        super(item, LABEL, PRICE);
    }
}
