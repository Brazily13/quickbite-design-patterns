package com.quickbite.menu.factory;

import com.quickbite.menu.MenuItem;
import com.quickbite.menu.addons.AddOn;
import com.quickbite.menu.items.*;

import java.util.Arrays;
import java.util.List;

/** Factory Method pattern - CONCRETE CREATOR for "Drinks". */
public class DrinkFactory extends MenuCategoryFactory {

    @Override
    public String getCategoryName() {
        return "Drinks";
    }

    @Override
    public List<String> getItemCodes() {
        return Arrays.asList("D1", "D2", "D3");
    }

    @Override
    public List<AddOn> getAddOns() {
        return Arrays.asList(AddOn.EXTRA_ICE, AddOn.LEMON_SLICE, AddOn.FRESH_MINT, AddOn.LARGE_SIZE);
    }

    @Override
    protected MenuItem createItem(String code) {
        switch (code) {
            case "D1": return new Soda();
            case "D2": return new OrangeJuice();
            case "D3": return new Water();
            default:   return null;
        }
    }
}
