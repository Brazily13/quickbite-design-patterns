package com.quickbite.core;

import com.quickbite.notification.*;
import com.quickbite.order.Order;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/**
 * Singleton pattern.
 *
 * The one place where all orders live. Customer, Kitchen, Driver and Admin screens all call
 * OrderManager.getInstance(), so they always see the same orders. It also owns the shared
 * observers and attaches them to every order it places.
 */
public final class OrderManager {
    private static OrderManager instance;

    private final List<Order> orders = new ArrayList<>();
    private int nextId = 1001;

    private final CustomerNotifier customerNotifier = new CustomerNotifier();
    private final KitchenDisplay kitchenDisplay = new KitchenDisplay();
    private final DriverDispatcher driverDispatcher = new DriverDispatcher();
    private final SalesReport salesReport = new SalesReport();
    private final List<OrderObserver> extraObservers = new ArrayList<>();

    private OrderManager() {
        // private: nobody else can create a second manager
    }

    public static synchronized OrderManager getInstance() {
        if (instance == null) {
            instance = new OrderManager();
        }
        return instance;
    }

    /** Gives the paid order an id, attaches all observers, stores it and announces it as PLACED. */
    public Order placeOrder(Order order) {
        order.assignId(nextId++);
        order.attach(customerNotifier);
        order.attach(kitchenDisplay);
        order.attach(driverDispatcher);
        order.attach(salesReport);
        for (OrderObserver extra : extraObservers) {
            order.attach(extra);
        }
        orders.add(order);
        order.notifyObservers();
        return order;
    }

    /** Adds an observer to every existing order and to all future ones. */
    public void addGlobalObserver(OrderObserver observer) {
        extraObservers.add(observer);
        for (Order order : orders) {
            order.attach(observer);
        }
    }

    public Order findById(int id) {
        for (Order order : orders) {
            if (order.getId() == id) return order;
        }
        return null;
    }

    public List<Order> getAllOrders() {
        return Collections.unmodifiableList(orders);
    }

    public List<Order> getOrdersFor(Customer customer) {
        List<Order> result = new ArrayList<>();
        for (Order order : orders) {
            if (order.getCustomer() == customer) result.add(order);
        }
        return result;
    }

    public int countActive() {
        int count = 0;
        for (Order order : orders) {
            if (!order.isFinished()) count++;
        }
        return count;
    }

    public KitchenDisplay getKitchenDisplay()     { return kitchenDisplay; }
    public DriverDispatcher getDriverDispatcher() { return driverDispatcher; }
    public SalesReport getSalesReport()           { return salesReport; }
}
