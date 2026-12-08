package com.quickbite.ui;

import com.quickbite.core.OrderManager;
import com.quickbite.menu.MenuItem;
import com.quickbite.order.Order;

import java.util.List;

import static com.quickbite.ui.ConsoleUtils.*;

/** Kitchen side: shows the queue kept by the KitchenDisplay observer and moves orders forward. */
public class KitchenScreen {
    private final OrderManager manager = OrderManager.getInstance();

    public void show() {
        while (true) {
            header("KITCHEN QUEUE");
            List<Order> queue = manager.getKitchenDisplay().getQueue();
            if (queue.isEmpty()) {
                println("(no orders in the queue)");
            } else {
                int idWidth = columnWidth("ID", queue, o -> "#" + o.getId());
                int nameWidth = columnWidth("CUSTOMER", queue, o -> o.getCustomer().getName());
                println(pad("ID", idWidth) + pad("CUSTOMER", nameWidth) + "STATUS");
                for (Order order : queue) {
                    println(bold(pad("#" + order.getId(), idWidth) + pad(order.getCustomer().getName(), nameWidth)
                            + order.getStatus()));
                    for (MenuItem item : order.getItems()) {
                        println("     - " + item.getDescription());
                    }
                }
            }
            line();
            println("1) Advance order (start preparing / mark ready)");
            println("2) Cancel order");
            println("0) Back");
            int choice = readInt("Select", 0, 2);
            if (choice == 0) return;
            if (choice == 1) advance(queue);
            else cancel();
        }
    }

    private void advance(List<Order> queue) {
        Order order = manager.findById(readInt("Order id", 0, Integer.MAX_VALUE));
        if (order == null || !queue.contains(order)) {
            error("That order is not in the kitchen queue.");
            return;
        }
        String before = order.getStatus();
        order.next();                          // PLACED -> PREPARING or PREPARING -> READY_FOR_PICKUP
        success("#" + order.getId() + ": " + before + " -> " + order.getStatus());
    }

    private void cancel() {
        int id = readInt("Order id", 0, Integer.MAX_VALUE);
        Order order = manager.findById(id);
        if (order == null) {
            error("No order #" + id + ".");
            return;
        }
        try {
            order.cancel();
            success("Order #" + id + " cancelled.");
        } catch (IllegalStateException e) {
            error(e.getMessage());             // the State pattern refused the action
        }
    }
}
