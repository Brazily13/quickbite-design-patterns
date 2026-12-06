package com.quickbite.delivery;

import com.quickbite.order.Order;

import java.util.Locale;

/** Strategy pattern - CONCRETE STRATEGY: same fee for every order. */
public class FlatFee implements DeliveryFeeStrategy {
    private final double fee;

    public FlatFee(double fee) {
        this.fee = fee;
    }

    @Override
    public double calculateFee(Order order) {
        return fee;
    }

    @Override
    public String getDescription() {
        return String.format(Locale.US, "Flat fee %.2f", fee);
    }
}
