package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

import java.util.Locale;

/**
 * The list of add-ons a customer can choose from. Each constant knows which decorator to wrap with,
 * so the UI only says "apply this add-on" and never creates decorators itself.
 * New add-on = one decorator class + one constant here.
 */
public enum AddOn {
    EXTRA_CHEESE("Extra Cheese", plus(ExtraCheese.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new ExtraCheese(item); }
    },
    BACON("Bacon", plus(Bacon.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new Bacon(item); }
    },
    EXTRA_SAUCE("Extra Sauce", plus(ExtraSauce.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new ExtraSauce(item); }
    },
    JALAPENOS("Jalapenos", plus(Jalapenos.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new Jalapenos(item); }
    },
    LARGE_SIZE("Large Size", String.format(Locale.US, "x%.2f", LargeSize.MULTIPLIER)) {
        @Override public MenuItem applyTo(MenuItem item) { return new LargeSize(item); }
    };

    private final String label;
    private final String priceText;

    AddOn(String label, String priceText) {
        this.label = label;
        this.priceText = priceText;
    }

    public abstract MenuItem applyTo(MenuItem item);

    public String getLabel()     { return label; }
    public String getPriceText() { return priceText; }

    private static String plus(double price) {
        return String.format(Locale.US, "+%.2f", price);
    }
}
