package com.quickbite.ui;

import com.quickbite.core.OrderManager;
import com.quickbite.order.Order;

import java.util.List;

import static com.quickbite.ui.ConsoleUtils.*;

/** Driver side: shows the pickup list kept by the DriverDispatcher observer. */
public class DriverScreen {
    private final OrderManager manager = OrderManager.getInstance();

    public void show() {
        while (true) {
            header("DRIVER: PICKUPS");
            List<Order> pickups = manager.getDriverDispatcher().getPickups();
            if (pickups.isEmpty()) {
                println("(nothing to deliver right now)");
            }
            int idWidth = columnWidth("ID", pickups, o -> "#" + o.getId());
            int nameWidth = columnWidth("CUSTOMER", pickups, o -> o.getCustomer().getName());
            if (!pickups.isEmpty()) {
                println(pad("ID", idWidth) + pad("CUSTOMER", nameWidth) + "STATUS");
            }
            for (Order order : pickups) {
                println(bold(pad("#" + order.getId(), idWidth) + pad(order.getCustomer().getName(), nameWidth)
                        + order.getStatus()));
                println("     " + order.getCustomer().getAddress() + " (" + order.getCustomer().getDistanceKm()
                        + " km)  -  " + money(order.getTotal()) + "  " + order.getPaymentMethod());
            }
            line();
            println("1) Advance order (pick up / mark delivered)");
            println("0) Back");
            if (readInt("Select", 0, 1) == 0) return;

            Order order = manager.findById(readInt("Order id", 0, Integer.MAX_VALUE));
            if (order == null || !pickups.contains(order)) {
                error("That order is not on the pickup list.");
                continue;
            }
            String before = order.getStatus();
            order.next();                      // READY_FOR_PICKUP -> OUT_FOR_DELIVERY -> DELIVERED
            success("#" + order.getId() + ": " + before + " -> " + order.getStatus());
        }
    }
}
