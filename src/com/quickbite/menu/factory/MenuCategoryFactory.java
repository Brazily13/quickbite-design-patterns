package com.quickbite.menu.factory;

import com.quickbite.menu.MenuItem;
import com.quickbite.menu.addons.AddOn;

import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;

/**
 * Factory Method pattern - CREATOR.
 *
 * Declares the factory method {@link #createItem(String)}. Subclasses (one per menu category)
 * decide which concrete MenuItem class to instantiate, so the UI never writes "new Burger()".
 */
public abstract class MenuCategoryFactory {

    /** The factory method: returns a new item for the code, or null if the code is unknown. */
    protected abstract MenuItem createItem(String code);

    public abstract String getCategoryName();

    public abstract List<String> getItemCodes();

    /** The add-ons that make sense for this category (no bacon on cheesecake). */
    public abstract List<AddOn> getAddOns();

    /** Uses the factory method and adds validation shared by every category. */
    public MenuItem orderItem(String code) {
        if (code == null || code.trim().isEmpty()) {
            throw new IllegalArgumentException("Please enter an item code.");
        }
        MenuItem item = createItem(code.trim().toUpperCase());
        if (item == null) {
            throw new IllegalArgumentException("Unknown item code '" + code + "' in " + getCategoryName() + ".");
        }
        return item;
    }

    /** Code -> item, in display order. Used by the UI to print the menu. */
    public Map<String, MenuItem> getMenu() {
        Map<String, MenuItem> menu = new LinkedHashMap<>();
        for (String code : getItemCodes()) {
            menu.put(code, createItem(code));
        }
        return menu;
    }
}
