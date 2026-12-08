package com.quickbite.ui;

import com.quickbite.core.OrderManager;
import com.quickbite.notification.SalesReport;
import com.quickbite.order.Order;

import java.util.List;
import java.util.Map;

import static com.quickbite.ui.ConsoleUtils.*;

/** Admin side: numbers collected by the SalesReport observer plus every order in the system. */
public class AdminScreen {
    private final OrderManager manager = OrderManager.getInstance();

    public void show() {
        SalesReport report = manager.getSalesReport();
        header("ADMIN REPORT");
        println("Orders: " + manager.getAllOrders().size()
                + "   Delivered: " + report.getDeliveredCount()
                + "   Cancelled: " + report.getCancelledCount()
                + "   Active: " + manager.countActive());
        println(bold("Revenue (delivered): " + money(report.getRevenue())));
        StringBuilder byPayment = new StringBuilder("By payment: ");
        if (report.getRevenueByPayment().isEmpty()) {
            byPayment.append("-");
        }
        for (Map.Entry<String, Double> entry : report.getRevenueByPayment().entrySet()) {
            byPayment.append(entry.getKey()).append(" ").append(money(entry.getValue())).append("  ");
        }
        println(byPayment.toString());

        header("ALL ORDERS");
        List<Order> orders = manager.getAllOrders();
        int idWidth = columnWidth("ID", orders, o -> "#" + o.getId());
        int nameWidth = columnWidth("CUSTOMER", orders, o -> o.getCustomer().getName());
        int statusWidth = columnWidth("STATUS", orders, Order::getStatus);
        int totalWidth = columnWidth("TOTAL", orders, o -> money(o.getTotal()));   // right-aligned
        println(pad("ID", idWidth) + pad("CUSTOMER", nameWidth) + pad("STATUS", statusWidth)
                + padLeft("TOTAL", totalWidth) + "  PAYMENT");
        for (Order order : orders) {
            println(pad("#" + order.getId(), idWidth) + pad(order.getCustomer().getName(), nameWidth)
                    + pad(order.getStatus(), statusWidth) + padLeft(money(order.getTotal()), totalWidth)
                    + "  " + order.getPaymentMethod());
        }
        pause();
    }
}
