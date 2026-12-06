package com.quickbite.notification;

import com.quickbite.order.Order;
import com.quickbite.order.state.*;

import java.util.Locale;

/** Observer pattern - CONCRETE OBSERVER: writes a friendly message into the customer's inbox. */
public class CustomerNotifier implements OrderObserver {

    @Override
    public void update(Order order) {
        order.getCustomer().addNotification(messageFor(order));
    }

    private String messageFor(Order order) {
        OrderState state = order.getState();
        int id = order.getId();
        if (state instanceof PlacedState) {
            return String.format(Locale.US, "Order #%d received. Total %.2f (%s).",
                    id, order.getTotal(), order.getPaymentMethod());
        } else if (state instanceof PreparingState) {
            return "Your order #" + id + " is being prepared.";
        } else if (state instanceof ReadyForPickupState) {
            return "Your order #" + id + " is ready and waiting for a driver.";
        } else if (state instanceof OutForDeliveryState) {
            return "Your order #" + id + " is out for delivery!";
        } else if (state instanceof DeliveredState) {
            return "Order #" + id + " delivered. Enjoy your meal!";
        } else if (state instanceof CancelledState) {
            return "Order #" + id + " was cancelled.";
        }
        return "Order #" + id + " is now " + order.getStatus() + ".";
    }
}
