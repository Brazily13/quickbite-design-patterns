package com.quickbite.payment;

/** Strategy pattern - STRATEGY interface for paying an order. */
public interface PaymentStrategy {
    PaymentResult pay(double amount);
    /** Short name used on receipts and in the sales report, e.g. "Cash", "Card", "Wallet". */
    String getMethodName();
}
