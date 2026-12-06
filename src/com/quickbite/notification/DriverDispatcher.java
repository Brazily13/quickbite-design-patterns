package com.quickbite.notification;

import com.quickbite.order.Order;
import com.quickbite.order.state.OutForDeliveryState;
import com.quickbite.order.state.ReadyForPickupState;

import java.util.ArrayList;
import java.util.List;

/**
 * Observer pattern - CONCRETE OBSERVER: keeps the drivers' pickup list up to date.
 * An order is on the list while it is READY_FOR_PICKUP or OUT_FOR_DELIVERY.
 */
public class DriverDispatcher implements OrderObserver {
    private final List<Order> pickups = new ArrayList<>();

    @Override
    public void update(Order order) {
        boolean belongsHere = order.getState() instanceof ReadyForPickupState
                || order.getState() instanceof OutForDeliveryState;
        if (belongsHere && !pickups.contains(order)) {
            pickups.add(order);
        } else if (!belongsHere) {
            pickups.remove(order);
        }
    }

    public List<Order> getPickups() {
        return new ArrayList<>(pickups);
    }
}
