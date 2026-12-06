package com.quickbite.delivery;

import com.quickbite.order.Order;

/** Strategy pattern - STRATEGY interface for calculating the delivery fee. */
public interface DeliveryFeeStrategy {
    double calculateFee(Order order);
    String getDescription();
}
