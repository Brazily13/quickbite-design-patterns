package com.quickbite.menu.addons;

import com.quickbite.menu.MenuItem;

/**
 * Decorator pattern - DECORATOR.
 *
 * Is a MenuItem AND holds a MenuItem. By default it forwards every call to the wrapped item;
 * concrete add-ons override what they change (description and price).
 */
public abstract class AddOnDecorator implements MenuItem {
    protected final MenuItem wrapped;

    protected AddOnDecorator(MenuItem wrapped) {
        this.wrapped = wrapped;
    }

    @Override public String getName()        { return wrapped.getName(); }
    @Override public String getDescription() { return wrapped.getDescription(); }
    @Override public double getPrice()       { return wrapped.getPrice(); }
}
