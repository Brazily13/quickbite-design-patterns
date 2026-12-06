package com.quickbite.ui;

import com.quickbite.core.OrderManager;
import com.quickbite.notification.SalesReport;
import com.quickbite.order.Order;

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
        println(pad("ID", 7) + pad("CUSTOMER", 10) + pad("STATUS", 18) + padLeft("TOTAL", 9) + "  " + "PAYMENT");
        for (Order order : manager.getAllOrders()) {
            println(pad("#" + order.getId(), 7) + pad(order.getCustomer().getName(), 10)
                    + pad(order.getStatus(), 18) + padLeft(money(order.getTotal()), 9)
                    + "  " + order.getPaymentMethod());
        }
        pause();
    }
}
