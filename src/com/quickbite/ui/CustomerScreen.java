package com.quickbite.ui;

import com.quickbite.core.Customer;
import com.quickbite.core.Notification;
import com.quickbite.core.OrderManager;
import com.quickbite.delivery.DeliveryFeeStrategy;
import com.quickbite.delivery.DistanceBasedFee;
import com.quickbite.delivery.FlatFee;
import com.quickbite.delivery.FreeAboveThreshold;
import com.quickbite.menu.MenuItem;
import com.quickbite.menu.addons.AddOn;
import com.quickbite.menu.factory.MenuCategoryFactory;
import com.quickbite.order.Cart;
import com.quickbite.order.Order;
import com.quickbite.payment.*;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Map;

import static com.quickbite.ui.ConsoleUtils.*;

/** Customer side: browse (Factory Method), customize (Decorator), checkout (Strategy), track (State/Observer). */
public class CustomerScreen {
    private final Customer customer;
    private final List<MenuCategoryFactory> categories;
    private final OrderManager manager = OrderManager.getInstance();

    public CustomerScreen(Customer customer, List<MenuCategoryFactory> categories) {
        this.customer = customer;
        this.categories = categories;
    }

    public void show() {
        while (true) {
            header("CUSTOMER: " + customer.getName());
            println("1) Browse menu & add items");
            println("2) View cart (" + customer.getCart().size() + " items)");
            println("3) Checkout");
            println("4) Track my orders");
            println("5) Notifications (" + customer.getUnreadCount() + " new)");
            println("6) Cancel an order");
            println("0) Back");
            switch (readInt("Select", 0, 6)) {
                case 1: browseMenu(); break;
                case 2: viewCart(); break;
                case 3: checkout(); break;
                case 4: trackOrders(); break;
                case 5: showNotifications(); break;
                case 6: cancelOrder(); break;
                default: return;
            }
        }
    }

    // ---------------- Factory Method ----------------

    private void browseMenu() {
        while (true) {
            header("MENU CATEGORIES");
            for (int i = 0; i < categories.size(); i++) {
                println((i + 1) + ") " + categories.get(i).getCategoryName());
            }
            println("0) Back");
            int choice = readInt("Select", 0, categories.size());
            if (choice == 0) return;
            browseCategory(categories.get(choice - 1));
        }
    }

    private void browseCategory(MenuCategoryFactory factory) {
        while (true) {
            header("MENU: " + factory.getCategoryName());
            println(pad("CODE", 6) + pad("ITEM", 30) + padLeft("PRICE", 10));
            for (Map.Entry<String, MenuItem> entry : factory.getMenu().entrySet()) {
                println(pad(entry.getKey(), 6) + pad(entry.getValue().getName(), 30)
                        + padLeft(money(entry.getValue().getPrice()), 10));
            }
            line();
            String code = readLine("Enter code to add (0 = back)");
            if (code.equals("0")) return;
            try {
                MenuItem item = factory.orderItem(code);   // the factory decides the concrete class
                item = customize(item, factory.getAddOns());   // only add-ons that fit this category
                customer.getCart().add(item);
                success("Added: " + item.getDescription() + "  " + money(item.getPrice()));
            } catch (IllegalArgumentException e) {
                error(e.getMessage());
            }
        }
    }

    // ---------------- Decorator ----------------

    private MenuItem customize(MenuItem item, List<AddOn> addOns) {
        while (true) {
            header("CUSTOMIZE: " + item.getName());
            println("Current: " + bold(item.getDescription()) + "  " + money(item.getPrice()));
            line();
            for (int i = 0; i < addOns.size(); i++) {
                AddOn addOn = addOns.get(i);
                println((i + 1) + ") " + pad(addOn.getLabel(), 18) + addOn.getPriceText());
            }
            println("0) Done - add to cart");
            int choice = readInt("Select", 0, addOns.size());
            if (choice == 0) return item;
            item = addOns.get(choice - 1).applyTo(item);   // wrap the item in one more decorator
        }
    }

    // ---------------- Cart ----------------

    private void viewCart() {
        Cart cart = customer.getCart();
        while (true) {
            header("CART");
            if (cart.isEmpty()) {
                println("Your cart is empty.");
                pause();
                return;
            }
            int width = printItems(cart.getItems());
            line();
            println(pad("Subtotal", width) + padLeft(money(cart.getSubtotal()), 10));
            blank();
            println("1) Remove an item   2) Clear cart   0) Back");
            int choice = readInt("Select", 0, 2);
            if (choice == 0) return;
            if (choice == 1) {
                int index = readInt("Item number", 1, cart.size());
                MenuItem removed = cart.remove(index - 1);
                success("Removed: " + removed.getDescription());
            } else {
                cart.clear();
                success("Cart cleared.");
            }
        }
    }

    // ---------------- Strategy ----------------

    private void checkout() {
        Cart cart = customer.getCart();
        if (cart.isEmpty()) {
            error("Your cart is empty. Add something from the menu first.");
            return;
        }
        Order order = new Order(customer, cart.getItems());
        CheckoutService checkout = new CheckoutService();

        header("CHECKOUT");
        int width = printItems(order.getItems());
        line();
        println(pad("Subtotal", width) + padLeft(money(order.getSubtotal()), 10));

        // 1) Delivery fee strategy
        List<DeliveryFeeStrategy> feeOptions = Arrays.asList(
                new FlatFee(20.00),
                new DistanceBasedFee(5.00, 10.00),
                new FreeAboveThreshold(300.00, 25.00));
        blank();
        println("Delivery to " + customer.getAddress() + " (" + customer.getDistanceKm() + " km)");
        for (int i = 0; i < feeOptions.size(); i++) {
            DeliveryFeeStrategy option = feeOptions.get(i);
            println((i + 1) + ") " + pad(option.getDescription(), 34)
                    + "-> " + padLeft(money(option.calculateFee(order)), 8));
        }
        DeliveryFeeStrategy feeStrategy = feeOptions.get(readInt("Delivery option", 1, feeOptions.size()) - 1);
        checkout.setDeliveryFeeStrategy(feeStrategy);
        println(pad("Delivery fee", width) + padLeft(money(checkout.calculateDeliveryFee(order)), 10));
        println(bold(pad("TOTAL", width) + padLeft(money(checkout.calculateTotal(order)), 10)));

        // 2) Payment strategy (retry until one works or the customer gives up)
        while (true) {
            blank();
            println("Pay with:  1) Cash on delivery   2) Card   3) Wallet (balance "
                    + money(customer.getWalletBalance()) + ")   0) Cancel");
            int choice = readInt("Select", 0, 3);
            if (choice == 0) {
                println("Checkout cancelled. Your cart is unchanged.");
                return;
            }
            checkout.setPaymentStrategy(createPayment(choice));
            PaymentResult result = checkout.checkout(order);
            if (result.isSuccess()) {
                manager.placeOrder(order);
                cart.clear();
                success("Order #" + order.getId() + " placed. " + result.getMessage());
                pause();
                return;
            }
            error("Payment failed: " + result.getMessage() + " Choose another method.");
        }
    }

    private PaymentStrategy createPayment(int choice) {
        switch (choice) {
            case 1:  return new CashOnDelivery();
            case 2:  return new CardPayment(readLine("Card number (16 digits, test only)"));
            default: return new WalletPayment(customer);
        }
    }

    // ---------------- Tracking (State + Observer results) ----------------

    private void trackOrders() {
        header("MY ORDERS");
        List<Order> orders = manager.getOrdersFor(customer);
        if (orders.isEmpty()) {
            println("You have no orders yet.");
        }
        for (Order order : orders) {
            println(bold(pad("#" + order.getId(), 7) + pad(order.getStatus(), 18))
                    + padLeft(money(order.getTotal()), 10) + "  " + order.getPaymentMethod());
            for (MenuItem item : order.getItems()) {
                println("     - " + item.getDescription());
            }
        }
        pause();
    }

    private void showNotifications() {
        header("NOTIFICATIONS");
        List<Notification> inbox = customer.getInbox();
        if (inbox.isEmpty()) {
            println("No notifications yet.");
        }
        for (Notification n : inbox) {
            println((n.isRead() ? "  " : "* ") + n.getTimeText() + "  " + n.getMessage());
        }
        customer.markAllRead();
        pause();
    }

    private void cancelOrder() {
        List<Order> active = new ArrayList<>();
        for (Order order : manager.getOrdersFor(customer)) {
            if (!order.isFinished()) active.add(order);
        }
        header("CANCEL AN ORDER");
        if (active.isEmpty()) {
            println("You have no active orders.");
            pause();
            return;
        }
        for (Order order : active) {
            println(pad("#" + order.getId(), 7) + order.getStatus());
        }
        int id = readInt("Order id (0 = back)", 0, Integer.MAX_VALUE);
        if (id == 0) return;
        Order order = manager.findById(id);
        if (order == null || order.getCustomer() != customer) {
            error("You have no order #" + id + ".");
            return;
        }
        try {
            order.cancel();                    // the current state decides if this is allowed
            success("Order #" + id + " cancelled.");
        } catch (IllegalStateException e) {
            error(e.getMessage());
        }
    }

    /**
     * Prints numbered items with their prices lined up. The text column grows when an item has a
     * long description (many add-ons). Returns its width so Subtotal/TOTAL can line up too.
     */
    private int printItems(List<MenuItem> items) {
        List<String> labels = new ArrayList<>();
        for (int i = 0; i < items.size(); i++) {
            labels.add((i + 1) + ". " + items.get(i).getDescription());
        }
        int width = Math.max(44, columnWidth("", labels, label -> label));
        for (int i = 0; i < items.size(); i++) {
            println(pad(labels.get(i), width) + padLeft(money(items.get(i).getPrice()), 10));
        }
        return width;
    }
}
