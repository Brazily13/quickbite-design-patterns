package com.quickbite.order.state;

import com.quickbite.order.Order;

/** State pattern - CONCRETE STATE: OUT_FOR_DELIVERY. */
public class OutForDeliveryState implements OrderState {

    @Override
    public void next(Order order) {
        order.setState(new DeliveredState());
    }

    @Override
    public void cancel(Order order) {
        throw new IllegalStateException("Cannot cancel order #" + order.getId() + ": it is already on the way.");
    }

    @Override
    public String getName() {
        return "OUT_FOR_DELIVERY";
    }

    @Override
    public boolean isFinal() {
        return false;
    }
}
