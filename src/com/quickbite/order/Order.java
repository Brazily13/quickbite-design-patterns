package com.quickbite.order;

import com.quickbite.core.Customer;
import com.quickbite.menu.MenuItem;
import com.quickbite.notification.OrderObserver;
import com.quickbite.order.state.OrderState;
import com.quickbite.order.state.PlacedState;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/**
 * A customer's order.
 *
 * Pattern roles:
 *  - State:    CONTEXT. Holds the current OrderState and delegates next()/cancel() to it.
 *  - Observer: CONCRETE SUBJECT. Every state change notifies all attached observers.
 */
public class Order implements OrderSubject {
    private int id;                       // 0 until OrderManager places the order
    private final Customer customer;
    private final List<MenuItem> items;
    private final List<OrderObserver> observers = new ArrayList<>();
    private OrderState state = new PlacedState();

    private double deliveryFee;
    private double total;
    private String paymentMethod = "-";
    private String deliveryRule = "-";

    public Order(Customer customer, List<MenuItem> items) {
        this.customer = customer;
        this.items = new ArrayList<>(items);
    }

    // ---------------- State pattern: the context delegates to its state ----------------

    /** Move to the next step of the lifecycle. The current state decides what "next" means. */
    public void next() {
        state.next(this);
    }

    /** Try to cancel. The current state decides whether that is allowed. */
    public void cancel() {
        state.cancel(this);
    }

    /** Called by state objects only. Changing state is what triggers the observers. */
    public void setState(OrderState newState) {
        this.state = newState;
        notifyObservers();
    }

    public OrderState getState() { return state; }
    public String getStatus()    { return state.getName(); }
    public boolean isFinished()  { return state.isFinal(); }

    // ---------------- Observer pattern: subject ----------------

    @Override
    public void attach(OrderObserver observer) {
        if (!observers.contains(observer)) {
            observers.add(observer);
        }
    }

    @Override
    public void detach(OrderObserver observer) {
        observers.remove(observer);
    }

    @Override
    public void notifyObservers() {
        for (OrderObserver observer : new ArrayList<>(observers)) {
            observer.update(this);
        }
    }

    // ---------------- Data ----------------

    /** Set once by OrderManager when the order is placed. */
    public void assignId(int id) {
        if (this.id != 0) {
            throw new IllegalStateException("Order already has id #" + this.id);
        }
        this.id = id;
    }

    /** Filled in by CheckoutService after a successful payment. */
    public void setCharges(double deliveryFee, double total, String paymentMethod, String deliveryRule) {
        this.deliveryFee = deliveryFee;
        this.total = total;
        this.paymentMethod = paymentMethod;
        this.deliveryRule = deliveryRule;
    }

    public double getSubtotal() {
        double sum = 0;
        for (MenuItem item : items) {
            sum += item.getPrice();
        }
        return sum;
    }

    public int getId()                { return id; }
    public Customer getCustomer()     { return customer; }
    public List<MenuItem> getItems()  { return Collections.unmodifiableList(items); }
    public double getDeliveryFee()    { return deliveryFee; }
    public double getTotal()          { return total; }
    public String getPaymentMethod()  { return paymentMethod; }
    public String getDeliveryRule()   { return deliveryRule; }
}
