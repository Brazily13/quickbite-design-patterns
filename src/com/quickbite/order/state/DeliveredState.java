package com.quickbite.order.state;

import com.quickbite.order.Order;

/** State pattern - CONCRETE STATE: DELIVERED. */
public class DeliveredState implements OrderState {

    @Override
    public void next(Order order) {
        throw new IllegalStateException("Order #" + order.getId() + " is already delivered.");
    }

    @Override
    public void cancel(Order order) {
        throw new IllegalStateException("Cannot cancel order #" + order.getId() + ": it was already delivered.");
    }

    @Override
    public String getName() {
        return "DELIVERED";
    }

    @Override
    public boolean isFinal() {
        return true;
    }
}
