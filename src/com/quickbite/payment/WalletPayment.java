package com.quickbite.payment;

import com.quickbite.core.Customer;

import java.util.Locale;

/** Strategy pattern - CONCRETE STRATEGY: pay from the customer's in-app wallet balance. */
public class WalletPayment implements PaymentStrategy {
    private final Customer customer;

    public WalletPayment(Customer customer) {
        this.customer = customer;
    }

    @Override
    public PaymentResult pay(double amount) {
        if (!customer.deductFromWallet(amount)) {
            return PaymentResult.failure(String.format(Locale.US,
                    "insufficient wallet balance (%.2f available).", customer.getWalletBalance()));
        }
        return PaymentResult.success(String.format(Locale.US,
                "Paid %.2f from wallet. New balance: %.2f.", amount, customer.getWalletBalance()));
    }

    @Override
    public String getMethodName() {
        return "Wallet";
    }
}
