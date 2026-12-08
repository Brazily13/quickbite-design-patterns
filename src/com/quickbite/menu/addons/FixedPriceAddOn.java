package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/**
 * Decorator pattern - shared base for add-ons that add their name and a fixed price.
 *
 * Twelve add-ons behave the same way, so that logic lives here once and each concrete add-on
 * only passes its label and price to this constructor (no duplicated getDescription/getPrice).
 */
public abstract class FixedPriceAddOn extends AddOnDecorator {
    private final String label;
    private final double extraPrice;

    protected FixedPriceAddOn(MenuItem wrapped, String label, double extraPrice) {
        super(wrapped);
        this.label = label;
        this.extraPrice = extraPrice;
    }

    @Override
    public String getDescription() {
        return wrapped.getDescription() + " + " + label;
    }

    @Override
    public double getPrice() {
        return wrapped.getPrice() + extraPrice;
    }
}
