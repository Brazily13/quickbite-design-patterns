#pragma once

#include <algorithm>
#include <cctype>
#include <string>
using namespace std;

#include "patterns/Customer.h"
#include "patterns/Order.h"
#include "util/Format.h"

// =============================================================================================
// STRATEGY PATTERN (Lab 3, Phone + NotificationBehavior)
// Strategies: PaymentStrategy and DeliveryFeeStrategy.
// Concrete Strategies: CashPayment, CardPayment, WalletPayment (and SplitPayment in Composite.h);
// FlatFee, DistanceFee, FreeDeliveryOver.
// Context: Checkout holds one of each and can swap them at run time.
// Use: pick how to pay and how to price delivery without if-checks in Checkout.
// =============================================================================================

// ---------------- Strategy 1: how the customer pays ----------------

// Base class for every way to pay.
class PaymentStrategy {
protected:
    string message;   // what happened, to show the customer

public:
    virtual bool pay(double amount) = 0;      // takes the money, returns true on success
    virtual void refund(double amount) = 0;   // gives back money that pay() took
    virtual string getName() const = 0;       // e.g. "Cash"
    string getMessage() const { return message; }   // result of the last pay or refund
    virtual ~PaymentStrategy() = default;
};

// Pay the driver in cash. Always succeeds.
class CashPayment : public PaymentStrategy {
public:
    bool pay(double amount) override {
        message = "Pay " + fixed2(amount) + " in cash to the driver.";
        return true;
    }
    void refund(double) override {
        message = "No cash was collected, so there is nothing to give back.";
    }
    string getName() const override { return "Cash"; }
};

// Pay by card. SIMULATED: no real money moves. Any 16-digit number works.
class CardPayment : public PaymentStrategy {
private:
    string digits;   // card number with spaces and dashes removed

public:
    // Keeps only the digits of the number.
    CardPayment(string cardNumber) {
        for (char c : cardNumber) {
            if (c != ' ' && c != '-') digits += c;
        }
    }

    // True if the number has exactly 16 digits.
    bool isValid() const {
        if (digits.size() != 16) return false;
        for (char c : digits) {
            if (!isdigit((unsigned char)c)) return false;
        }
        return true;
    }

    // Shows only the last 4 digits, e.g. "**** 4242".
    string getMaskedNumber() const { return isValid() ? "**** " + digits.substr(12) : "card"; }

    bool pay(double amount) override {
        if (!isValid()) {
            message = "card number must have 16 digits.";
            return false;
        }
        message = "Charged " + fixed2(amount) + " to card " + getMaskedNumber() + " (simulated).";
        return true;
    }
    void refund(double amount) override {
        message = "Refunded " + fixed2(amount) + " to card " + getMaskedNumber() + " (simulated).";
    }
    string getName() const override { return "Card"; }
};

// Pay from the customer's app wallet. Fails if the balance is too low.
class WalletPayment : public PaymentStrategy {
private:
    Customer* customer;

public:
    WalletPayment(Customer* customer) : customer(customer) {}

    bool pay(double amount) override {
        if (!customer->deductFromWallet(amount)) {
            message = "insufficient wallet balance (" + fixed2(customer->getWalletBalance()) + " available).";
            return false;
        }
        message = "Paid " + fixed2(amount) + " from wallet. New balance: " + fixed2(customer->getWalletBalance()) + ".";
        return true;
    }
    void refund(double amount) override {
        customer->addToWallet(amount);
        message = "Returned " + fixed2(amount) + " to the wallet. Balance: " + fixed2(customer->getWalletBalance()) + ".";
    }
    string getName() const override { return "Wallet"; }
};

// ---------------- Strategy 2: how the delivery fee is calculated ----------------

// Base class for every way to price delivery.
class DeliveryFeeStrategy {
public:
    virtual double calculateFee(double subtotal, double distanceKm) const = 0;   // returns the fee
    virtual string getDescription() const = 0;                                    // rule shown to the user
    virtual ~DeliveryFeeStrategy() = default;
};

// Same fee for every order.
class FlatFee : public DeliveryFeeStrategy {
private:
    double fee;

public:
    FlatFee(double fee) : fee(fee) {}
    double calculateFee(double, double) const override { return fee; }
    string getDescription() const override { return "Flat fee " + fixed2(fee); }
};

// Price per km to the customer, with a minimum fee.
class DistanceFee : public DeliveryFeeStrategy {
private:
    double pricePerKm;
    double minimumFee;

public:
    DistanceFee(double pricePerKm, double minimumFee) : pricePerKm(pricePerKm), minimumFee(minimumFee) {}
    double calculateFee(double, double distanceKm) const override {
        return max(minimumFee, distanceKm * pricePerKm);
    }
    string getDescription() const override {
        return "By distance " + fixed2(pricePerKm) + "/km (min " + fixed2(minimumFee) + ")";
    }
};

// Free delivery if the food costs at least `threshold`, else `feeBelow`.
class FreeDeliveryOver : public DeliveryFeeStrategy {
private:
    double threshold;
    double feeBelow;

public:
    FreeDeliveryOver(double threshold, double feeBelow) : threshold(threshold), feeBelow(feeBelow) {}
    double calculateFee(double subtotal, double) const override { return subtotal >= threshold ? 0.0 : feeBelow; }
    string getDescription() const override {
        return "Free over " + fixed2(threshold) + " (else " + fixed2(feeBelow) + ")";
    }
};

// ---------------- Context ----------------

// Works out the fee and takes payment using the chosen strategies.
class Checkout {
private:
    DeliveryFeeStrategy* deliveryFeeStrategy = nullptr;   // chosen fee rule
    PaymentStrategy* paymentStrategy = nullptr;           // chosen payment method

public:
    // Swap the strategies
    void setDeliveryFeeStrategy(DeliveryFeeStrategy* d) { deliveryFeeStrategy = d; }
    void setPaymentStrategy(PaymentStrategy* p) { paymentStrategy = p; }

    // Adds the fee, pays the total, and saves the charges on the order. False if payment fails.
    bool checkout(Order* order) {
        double subtotal = order->getSubtotal();
        double fee = deliveryFeeStrategy->calculateFee(subtotal, order->getCustomer()->getDistanceKm());
        double total = subtotal + fee;
        if (!paymentStrategy->pay(total)) {
            return false;
        }
        order->setCharges(fee, total, paymentStrategy->getName(), deliveryFeeStrategy->getDescription());
        return true;
    }

    string getMessage() const { return paymentStrategy->getMessage(); }   // payment result
};

// ---------------- Wallet top-up ----------------

// Adds money to a wallet by card. topUp() only takes a CardPayment*, so cash or wallet won't compile.
class WalletTopUp {
private:
    string message;   // result of the last top-up

public:
    // Allowed top-up range
    static constexpr double MIN_AMOUNT = 10.00;
    static constexpr double MAX_AMOUNT = 5000.00;

    // Charges the card and adds the amount to the wallet. False if out of range or the card fails.
    bool topUp(Customer* customer, CardPayment* card, double amount) {
        if (amount < MIN_AMOUNT || amount > MAX_AMOUNT) {
            message = "a top-up must be from " + money(MIN_AMOUNT) + " to " + money(MAX_AMOUNT) + ".";
            return false;
        }
        if (!card->pay(amount)) {
            message = card->getMessage();
            return false;
        }
        customer->addToWallet(amount);
        customer->addNotification("Wallet topped up with " + fixed2(amount) + " by card " + card->getMaskedNumber()
                                  + ". New balance: " + fixed2(customer->getWalletBalance()) + ".");
        message = card->getMessage() + " Added to " + customer->getName() + "'s wallet. New balance: "
                  + fixed2(customer->getWalletBalance()) + ".";
        return true;
    }

    string getMessage() const { return message; }
};
