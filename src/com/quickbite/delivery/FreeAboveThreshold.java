package com.quickbite.delivery;

import com.quickbite.order.Order;

import java.util.Locale;

/** Strategy pattern - CONCRETE STRATEGY: free delivery when the subtotal reaches a threshold. */
public class FreeAboveThreshold implements DeliveryFeeStrategy {
    private final double threshold;
    private final double feeBelowThreshold;

    public FreeAboveThreshold(double threshold, double feeBelowThreshold) {
        this.threshold = threshold;
        this.feeBelowThreshold = feeBelowThreshold;
    }

    @Override
    public double calculateFee(Order order) {
        return order.getSubtotal() >= threshold ? 0.0 : feeBelowThreshold;
    }

    @Override
    public String getDescription() {
        return String.format(Locale.US, "Free over %.2f (else %.2f)", threshold, feeBelowThreshold);
    }
}
