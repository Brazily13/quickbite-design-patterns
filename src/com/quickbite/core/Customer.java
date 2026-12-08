package com.quickbite.core;

import com.quickbite.order.Cart;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/** A customer: delivery address, wallet, shopping cart and notification inbox. */
public class Customer {
    private final String name;
    private final String address;
    private final double distanceKm;
    private double walletBalance;
    private final Cart cart = new Cart();
    private final List<Notification> inbox = new ArrayList<>();

    public Customer(String name, String address, double distanceKm, double walletBalance) {
        if (name == null || name.trim().isEmpty()) {
            throw new IllegalArgumentException("Name is required.");
        }
        if (address == null || address.trim().isEmpty()) {
            throw new IllegalArgumentException("Address is required.");
        }
        if (distanceKm <= 0) {
            throw new IllegalArgumentException("Distance must be more than 0 km.");
        }
        if (walletBalance < 0) {
            throw new IllegalArgumentException("Wallet balance cannot be negative.");
        }
        this.name = name.trim();
        this.address = address.trim();
        this.distanceKm = distanceKm;
        this.walletBalance = walletBalance;
    }

    public String getName()          { return name; }
    public String getAddress()       { return address; }
    public double getDistanceKm()    { return distanceKm; }
    public double getWalletBalance() { return walletBalance; }
    public Cart getCart()            { return cart; }

    /** Returns false (and changes nothing) if the balance is too low. */
    public boolean deductFromWallet(double amount) {
        if (amount > walletBalance) {
            return false;
        }
        walletBalance -= amount;
        return true;
    }

    public void addNotification(String message) {
        inbox.add(new Notification(message));
    }

    public List<Notification> getInbox() {
        return Collections.unmodifiableList(inbox);
    }

    public int getUnreadCount() {
        int count = 0;
        for (Notification n : inbox) {
            if (!n.isRead()) count++;
        }
        return count;
    }

    public void markAllRead() {
        for (Notification n : inbox) {
            n.markRead();
        }
    }
}
