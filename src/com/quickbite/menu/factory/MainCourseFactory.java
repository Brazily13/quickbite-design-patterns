package com.quickbite.menu.factory;

import com.quickbite.menu.MenuItem;
import com.quickbite.menu.addons.AddOn;
import com.quickbite.menu.items.*;

import java.util.Arrays;
import java.util.List;

/** Factory Method pattern - CONCRETE CREATOR for "Main Courses". */
public class MainCourseFactory extends MenuCategoryFactory {

    @Override
    public String getCategoryName() {
        return "Main Courses";
    }

    @Override
    public List<String> getItemCodes() {
        return Arrays.asList("B1", "B2", "P1", "P2", "S1");
    }

    @Override
    public List<AddOn> getAddOns() {
        return Arrays.asList(AddOn.EXTRA_CHEESE, AddOn.BACON, AddOn.EXTRA_SAUCE,
                AddOn.JALAPENOS, AddOn.LARGE_SIZE);
    }

    @Override
    protected MenuItem createItem(String code) {
        switch (code) {
            case "B1": return new ClassicBurger();
            case "B2": return new DoubleBurger();
            case "P1": return new MargheritaPizza();
            case "P2": return new PepperoniPizza();
            case "S1": return new ChickenShawarma();
            default:   return null;
        }
    }
}
