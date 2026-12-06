package com.quickbite.delivery;

import com.quickbite.order.Order;

import java.util.Locale;

/** Strategy pattern - CONCRETE STRATEGY: price per km to the customer's address, with a minimum. */
public class DistanceBasedFee implements DeliveryFeeStrategy {
    private final double pricePerKm;
    private final double minimumFee;

    public DistanceBasedFee(double pricePerKm, double minimumFee) {
        this.pricePerKm = pricePerKm;
        this.minimumFee = minimumFee;
    }

    @Override
    public double calculateFee(Order order) {
        return Math.max(minimumFee, order.getCustomer().getDistanceKm() * pricePerKm);
    }

    @Override
    public String getDescription() {
        return String.format(Locale.US, "By distance %.2f/km (min %.2f)", pricePerKm, minimumFee);
    }
}
