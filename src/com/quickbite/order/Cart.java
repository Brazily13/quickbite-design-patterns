package com.quickbite.order;

import com.quickbite.menu.MenuItem;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/** Items a customer has chosen but not ordered yet. */
public class Cart {
    private final List<MenuItem> items = new ArrayList<>();

    public void add(MenuItem item)    { items.add(item); }
    public MenuItem remove(int index) { return items.remove(index); }
    public void clear()               { items.clear(); }
    public boolean isEmpty()          { return items.isEmpty(); }
    public int size()                 { return items.size(); }

    public List<MenuItem> getItems() {
        return Collections.unmodifiableList(items);
    }

    public double getSubtotal() {
        double sum = 0;
        for (MenuItem item : items) {
            sum += item.getPrice();
        }
        return sum;
    }
}
