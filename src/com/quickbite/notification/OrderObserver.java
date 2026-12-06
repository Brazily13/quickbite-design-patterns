package com.quickbite.notification;

import com.quickbite.order.Order;

/** Observer pattern - OBSERVER interface. Called every time an order changes state. */
public interface OrderObserver {
    void update(Order order);
}
