package com.quickbite.payment;

import com.quickbite.delivery.DeliveryFeeStrategy;
import com.quickbite.delivery.FlatFee;
import com.quickbite.order.Order;

/**
 * Strategy pattern - CONTEXT.
 *
 * Uses two strategies chosen at runtime: one for the delivery fee, one for payment.
 * Checkout never checks "which method is this?", so new methods need no change here.
 */
public class CheckoutService {
    private DeliveryFeeStrategy deliveryFeeStrategy = new FlatFee(20.00);
    private PaymentStrategy paymentStrategy;

    public void setDeliveryFeeStrategy(DeliveryFeeStrategy strategy) {
        this.deliveryFeeStrategy = strategy;
    }

    public void setPaymentStrategy(PaymentStrategy strategy) {
        this.paymentStrategy = strategy;
    }

    public double calculateDeliveryFee(Order order) {
        return deliveryFeeStrategy.calculateFee(order);
    }

    public double calculateTotal(Order order) {
        return order.getSubtotal() + calculateDeliveryFee(order);
    }

    /** Charges the order. On success the fee, total and payment method are recorded on the order. */
    public PaymentResult checkout(Order order) {
        if (paymentStrategy == null) {
            throw new IllegalStateException("No payment method selected.");
        }
        double fee = calculateDeliveryFee(order);
        double total = order.getSubtotal() + fee;
        PaymentResult result = paymentStrategy.pay(total);
        if (result.isSuccess()) {
            order.setCharges(fee, total, paymentStrategy.getMethodName(), deliveryFeeStrategy.getDescription());
        }
        return result;
    }
}
