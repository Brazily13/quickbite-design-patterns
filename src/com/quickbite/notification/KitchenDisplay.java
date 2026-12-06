package com.quickbite.notification;

import com.quickbite.order.Order;
import com.quickbite.order.state.PlacedState;
import com.quickbite.order.state.PreparingState;

import java.util.ArrayList;
import java.util.List;

/**
 * Observer pattern - CONCRETE OBSERVER: keeps the kitchen's queue up to date.
 * An order is in the queue while it is PLACED or PREPARING.
 */
public class KitchenDisplay implements OrderObserver {
    private final List<Order> queue = new ArrayList<>();

    @Override
    public void update(Order order) {
        boolean belongsHere = order.getState() instanceof PlacedState
                || order.getState() instanceof PreparingState;
        if (belongsHere && !queue.contains(order)) {
            queue.add(order);
        } else if (!belongsHere) {
            queue.remove(order);
        }
    }

    public List<Order> getQueue() {
        return new ArrayList<>(queue);
    }
}
