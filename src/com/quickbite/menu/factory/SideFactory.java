package com.quickbite.menu.factory;

import com.quickbite.menu.MenuItem;
import com.quickbite.menu.addons.AddOn;
import com.quickbite.menu.items.*;

import java.util.Arrays;
import java.util.List;

/** Factory Method pattern - CONCRETE CREATOR for "Sides". */
public class SideFactory extends MenuCategoryFactory {

    @Override
    public String getCategoryName() {
        return "Sides";
    }

    @Override
    public List<String> getItemCodes() {
        return Arrays.asList("F1", "F2", "F3");
    }

    @Override
    public List<AddOn> getAddOns() {
        return Arrays.asList(AddOn.EXTRA_CHEESE, AddOn.BACON, AddOn.EXTRA_SAUCE,
                AddOn.JALAPENOS, AddOn.LARGE_SIZE);
    }

    @Override
    protected MenuItem createItem(String code) {
        switch (code) {
            case "F1": return new Fries();
            case "F2": return new OnionRings();
            case "F3": return new GardenSalad();
            default:   return null;
        }
    }
}
