package com.quickbite.payment;

import java.util.Locale;

/** Strategy pattern - CONCRETE STRATEGY: the customer pays the driver in cash. */
public class CashOnDelivery implements PaymentStrategy {

    @Override
    public PaymentResult pay(double amount) {
        return PaymentResult.success(String.format(Locale.US, "Pay %.2f in cash to the driver.", amount));
    }

    @Override
    public String getMethodName() {
        return "Cash";
    }
}
