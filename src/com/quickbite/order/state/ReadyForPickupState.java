package com.quickbite.order.state;

import com.quickbite.order.Order;

/** State pattern - CONCRETE STATE: READY_FOR_PICKUP. */
public class ReadyForPickupState implements OrderState {

    @Override
    public void next(Order order) {
        order.setState(new OutForDeliveryState());
    }

    @Override
    public void cancel(Order order) {
        throw new IllegalStateException("Cannot cancel order #" + order.getId() + ": the food is ready and waiting for a driver.");
    }

    @Override
    public String getName() {
        return "READY_FOR_PICKUP";
    }

    @Override
    public boolean isFinal() {
        return false;
    }
}
