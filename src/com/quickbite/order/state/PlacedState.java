package com.quickbite.order.state;

import com.quickbite.order.Order;

/** State pattern - CONCRETE STATE: PLACED. */
public class PlacedState implements OrderState {

    @Override
    public void next(Order order) {
        order.setState(new PreparingState());
    }

    @Override
    public void cancel(Order order) {
        order.setState(new CancelledState());
    }

    @Override
    public String getName() {
        return "PLACED";
    }

    @Override
    public boolean isFinal() {
        return false;
    }
}
