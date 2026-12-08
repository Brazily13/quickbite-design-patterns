package com.quickbite.menu.factory;

import com.quickbite.menu.MenuItem;
import com.quickbite.menu.addons.AddOn;
import com.quickbite.menu.items.*;

import java.util.Arrays;
import java.util.List;

/** Factory Method pattern - CONCRETE CREATOR for "Desserts". */
public class DessertFactory extends MenuCategoryFactory {

    @Override
    public String getCategoryName() {
        return "Desserts";
    }

    @Override
    public List<String> getItemCodes() {
        return Arrays.asList("K1", "K2");
    }

    @Override
    public List<AddOn> getAddOns() {
        return Arrays.asList(AddOn.WHIPPED_CREAM, AddOn.CHOCOLATE_SAUCE, AddOn.CARAMEL_DRIZZLE,
                AddOn.ICE_CREAM_SCOOP, AddOn.SPRINKLES);
    }

    @Override
    protected MenuItem createItem(String code) {
        switch (code) {
            case "K1": return new ChocolateCake();
            case "K2": return new Cheesecake();
            default:   return null;
        }
    }
}
