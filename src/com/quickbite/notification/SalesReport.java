package com.quickbite.notification;

import com.quickbite.order.Order;
import com.quickbite.order.state.CancelledState;
import com.quickbite.order.state.DeliveredState;

import java.util.Collections;
import java.util.LinkedHashMap;
import java.util.Map;

/** Observer pattern - CONCRETE OBSERVER: collects revenue and counts for the admin report. */
public class SalesReport implements OrderObserver {
    private int deliveredCount;
    private int cancelledCount;
    private double revenue;
    private final Map<String, Double> revenueByPayment = new LinkedHashMap<>();

    @Override
    public void update(Order order) {
        if (order.getState() instanceof DeliveredState) {
            deliveredCount++;
            revenue += order.getTotal();
            revenueByPayment.merge(order.getPaymentMethod(), order.getTotal(), Double::sum);
        } else if (order.getState() instanceof CancelledState) {
            cancelledCount++;
        }
    }

    public int getDeliveredCount() { return deliveredCount; }
    public int getCancelledCount() { return cancelledCount; }
    public double getRevenue()     { return revenue; }

    public Map<String, Double> getRevenueByPayment() {
        return Collections.unmodifiableMap(revenueByPayment);
    }
}
