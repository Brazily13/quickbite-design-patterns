package com.quickbite.ui;

import com.quickbite.notification.OrderObserver;
import com.quickbite.order.Order;

/**
 * Observer pattern - CONCRETE OBSERVER living in the UI layer: prints every status change as it
 * happens. It was added without changing Order at all, which shows how open the design is.
 */
public class LiveFeedObserver implements OrderObserver {

    @Override
    public void update(Order order) {
        ConsoleUtils.live("Order #" + order.getId() + " (" + order.getCustomer().getName()
                + ") is now " + order.getStatus());
    }
}
