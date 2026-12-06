package com.quickbite.order.state;

import com.quickbite.order.Order;

/** State pattern - CONCRETE STATE: CANCELLED. */
public class CancelledState implements OrderState {

    @Override
    public void next(Order order) {
        throw new IllegalStateException("Order #" + order.getId() + " was cancelled and cannot move forward.");
    }

    @Override
    public void cancel(Order order) {
        throw new IllegalStateException("Order #" + order.getId() + " is already cancelled.");
    }

    @Override
    public String getName() {
        return "CANCELLED";
    }

    @Override
    public boolean isFinal() {
        return true;
    }
}
