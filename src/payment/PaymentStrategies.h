#pragma once

#include <string>

#include "payment/PaymentStrategy.h"

namespace quickbite {

class Customer;

// Strategy pattern - CONCRETE STRATEGIES.
// Composite pattern - LEAVES: each one pays on its own, or as one part of a SplitPayment.

/** The customer pays the driver in cash. */
class CashOnDelivery : public PaymentStrategy {
public:
    PaymentResult pay(double amount) override;
    PaymentResult refund(double amount) override;
    std::string getMethodName() const override { return "Cash"; }
};

/**
 * Card payment.
 * SIMULATED: no real payment happens. Only checks the number has 16 digits. Use test numbers
 * such as 4242 4242 4242 4242.
 */
class CardPayment : public PaymentStrategy {
public:
    explicit CardPayment(const std::string& cardNumber);
    PaymentResult pay(double amount) override;
    PaymentResult refund(double amount) override;
    std::string getMethodName() const override { return "Card"; }

    /** "**** 4242", or "card" if the number is not valid. */
    std::string getMaskedNumber() const;

private:
    bool isValid() const;

    std::string digits_;   // the number without spaces or dashes
};

/** Pay from the customer's in-app wallet balance. */
class WalletPayment : public PaymentStrategy {
public:
    explicit WalletPayment(Customer& customer) : customer_(customer) {}
    PaymentResult pay(double amount) override;
    PaymentResult refund(double amount) override;
    std::string getMethodName() const override { return "Wallet"; }

private:
    Customer& customer_;
};

}  // namespace quickbite
