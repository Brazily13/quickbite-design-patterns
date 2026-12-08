package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

import java.util.Locale;

/**
 * Every add-on the restaurant offers. Each constant knows which decorator to wrap with, so the UI
 * only says "apply this add-on" and never creates decorators itself.
 * Which add-ons a customer is offered depends on the category: see MenuCategoryFactory.getAddOns().
 * New add-on = one decorator class + one constant here + list it in the categories where it fits.
 */
public enum AddOn {
    // savoury toppings (mains & sides)
    EXTRA_CHEESE(ExtraCheese.LABEL, plus(ExtraCheese.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new ExtraCheese(item); }
    },
    BACON(Bacon.LABEL, plus(Bacon.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new Bacon(item); }
    },
    EXTRA_SAUCE(ExtraSauce.LABEL, plus(ExtraSauce.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new ExtraSauce(item); }
    },
    JALAPENOS(Jalapenos.LABEL, plus(Jalapenos.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new Jalapenos(item); }
    },
    // drink extras
    EXTRA_ICE(ExtraIce.LABEL, plus(ExtraIce.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new ExtraIce(item); }
    },
    LEMON_SLICE(LemonSlice.LABEL, plus(LemonSlice.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new LemonSlice(item); }
    },
    FRESH_MINT(FreshMint.LABEL, plus(FreshMint.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new FreshMint(item); }
    },
    // dessert toppings
    WHIPPED_CREAM(WhippedCream.LABEL, plus(WhippedCream.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new WhippedCream(item); }
    },
    CHOCOLATE_SAUCE(ChocolateSauce.LABEL, plus(ChocolateSauce.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new ChocolateSauce(item); }
    },
    CARAMEL_DRIZZLE(CaramelDrizzle.LABEL, plus(CaramelDrizzle.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new CaramelDrizzle(item); }
    },
    ICE_CREAM_SCOOP(IceCreamScoop.LABEL, plus(IceCreamScoop.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new IceCreamScoop(item); }
    },
    SPRINKLES(Sprinkles.LABEL, plus(Sprinkles.PRICE)) {
        @Override public MenuItem applyTo(MenuItem item) { return new Sprinkles(item); }
    },
    // size (mains, sides & drinks)
    LARGE_SIZE(LargeSize.LABEL, String.format(Locale.US, "x%.2f", LargeSize.MULTIPLIER)) {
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
