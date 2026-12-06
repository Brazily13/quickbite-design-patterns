package com.quickbite.order.state;

import com.quickbite.order.Order;

/** State pattern - CONCRETE STATE: PREPARING. */
public class PreparingState implements OrderState {

    @Override
    public void next(Order order) {
        order.setState(new ReadyForPickupState());
    }

    @Override
    public void cancel(Order order) {
        throw new IllegalStateException("Cannot cancel order #" + order.getId() + ": the kitchen is already preparing it.");
    }

    @Override
    public String getName() {
        return "PREPARING";
    }

    @Override
    public boolean isFinal() {
        return false;
    }
}
