package com.quickbite;

import com.quickbite.core.Customer;
import com.quickbite.core.OrderManager;
import com.quickbite.delivery.*;
import com.quickbite.menu.MenuItem;
import com.quickbite.menu.addons.*;
import com.quickbite.menu.factory.*;
import com.quickbite.order.Order;
import com.quickbite.payment.*;

import java.util.Arrays;
import java.util.List;

/**
 * Sample customers and orders so the demo starts with a busy restaurant. Orders are created through
 * the same factories, decorators, strategies and states as real ones.
 */
public final class SeedData {

    private SeedData() {
    }

    public static void load(List<Customer> customers) {
        Customer ahmed = new Customer("Ahmed", "12 Nile St.", 4.0, 150.00);
        Customer sara = new Customer("Sara", "5 Tahrir Sq.", 2.0, 500.00);
        Customer omar = new Customer("Omar", "88 Corniche Rd.", 9.0, 0.00);
        customers.addAll(Arrays.asList(ahmed, sara, omar));

        MenuCategoryFactory mains = new MainCourseFactory();
        MenuCategoryFactory sides = new SideFactory();
        MenuCategoryFactory drinks = new DrinkFactory();
        MenuCategoryFactory desserts = new DessertFactory();

        // Delivered yesterday: paid by card, free delivery (subtotal over 300)
        place(sara, Arrays.asList(
                        new Bacon(mains.orderItem("B2")),
                        new Bacon(mains.orderItem("B2")),
                        new LargeSize(sides.orderItem("F1")),
                        drinks.orderItem("D2")),
                new FreeAboveThreshold(300.00, 25.00), new CardPayment("4242 4242 4242 4242"), 4);

        // Cancelled right after ordering
        place(omar, Arrays.asList(desserts.orderItem("K2")),
                new FlatFee(20.00), new CashOnDelivery(), 0).cancel();

        // Ready and waiting for a driver
        place(omar, Arrays.asList(
                        new Jalapenos(mains.orderItem("S1")),
                        sides.orderItem("F1"),
                        drinks.orderItem("D1")),
                new DistanceBasedFee(5.00, 10.00), new CashOnDelivery(), 2);

        // In the kitchen right now, paid from wallet
        place(sara, Arrays.asList(
                        new LargeSize(new ExtraCheese(mains.orderItem("P1"))),
                        drinks.orderItem("D1")),
                new FlatFee(20.00), new WalletPayment(sara), 1);
    }

    private static Order place(Customer customer, List<MenuItem> items, DeliveryFeeStrategy fee,
                               PaymentStrategy payment, int stepsForward) {
        Order order = new Order(customer, items);
        CheckoutService checkout = new CheckoutService();
        checkout.setDeliveryFeeStrategy(fee);
        checkout.setPaymentStrategy(payment);
        PaymentResult result = checkout.checkout(order);
        if (!result.isSuccess()) {
            throw new IllegalStateException("Seed order failed: " + result.getMessage());
        }
        OrderManager.getInstance().placeOrder(order);
        for (int i = 0; i < stepsForward; i++) {
            order.next();
        }
        return order;
    }
}
