package com.quickbite.payment;

import java.util.Locale;

/**
 * Strategy pattern - CONCRETE STRATEGY: card payment.
 * SIMULATED: no real payment happens. Only checks the number has 16 digits. Use test numbers
 * such as 4242 4242 4242 4242.
 */
public class CardPayment implements PaymentStrategy {
    private final String digits;

    public CardPayment(String cardNumber) {
        this.digits = cardNumber == null ? "" : cardNumber.replaceAll("[\\s-]", "");
    }

    @Override
    public PaymentResult pay(double amount) {
        if (!digits.matches("\\d{16}")) {
            return PaymentResult.failure("card number must have 16 digits.");
        }
        return PaymentResult.success(String.format(Locale.US,
                "Charged %.2f to card **** %s (simulated).", amount, digits.substring(12)));
    }

    @Override
    public String getMethodName() {
        return "Card";
    }
}
