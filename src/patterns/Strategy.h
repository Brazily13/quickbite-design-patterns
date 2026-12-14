#pragma once

#include <algorithm>
#include <cctype>
#include <string>
using namespace std;

#include "patterns/Customer.h"
#include "patterns/Order.h"
#include "util/Format.h"

// =============================================================================================
// STRATEGY PATTERN  (same idea as Phone + NotificationBehavior in Lab 3)
//
// Two families of interchangeable algorithms, chosen while the program runs:
//
//   Strategy             PaymentStrategy      DeliveryFeeStrategy
//   Concrete Strategies  CashPayment          FlatFee
//                        CardPayment          DistanceFee
//                        WalletPayment        FreeDeliveryOver
//                        (SplitPayment, see Composite.h)
//   Context              Checkout  HAS-A one of each, swapped with setPaymentStrategy()
//                                  and setDeliveryFeeStrategy()
//
// Checkout never asks "is this cash or card?". A new payment method is just a new class.
// =============================================================================================

// ---------------- Strategy 1: how the customer pays ----------------

class PaymentStrategy {
protected:
    string message;   // what happened, to show the customer

public:
    virtual bool pay(double amount) = 0;      // true if the money was taken
    virtual void refund(double amount) = 0;   // give back money that pay() took
    virtual string getName() const = 0;       // "Cash", "Card", "Wallet"
    string getMessage() const { return message; }
    virtual ~PaymentStrategy() = default;
};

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

// SIMULATED: no real money moves. Any 16-digit number works, e.g. 4242 4242 4242 4242.
class CardPayment : public PaymentStrategy {
private:
    string digits;   // the card number without spaces or dashes

public:
    CardPayment(string cardNumber) {
        for (char c : cardNumber) {
            if (c != ' ' && c != '-') digits += c;
        }
    }

    bool isValid() const {
        if (digits.size() != 16) return false;
        for (char c : digits) {
            if (!isdigit((unsigned char)c)) return false;
        }
        return true;
    }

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

class DeliveryFeeStrategy {
public:
    virtual double calculateFee(double subtotal, double distanceKm) const = 0;
    virtual string getDescription() const = 0;
    virtual ~DeliveryFeeStrategy() = default;
};

// The same fee for every order.
class FlatFee : public DeliveryFeeStrategy {
private:
    double fee;

public:
    FlatFee(double fee) : fee(fee) {}
    double calculateFee(double, double) const override { return fee; }
    string getDescription() const override { return "Flat fee " + fixed2(fee); }
};

// A price per km to the customer's address, with a minimum.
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

// Free delivery when the food costs at least `threshold`.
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

class Checkout {
private:
    DeliveryFeeStrategy* deliveryFeeStrategy = nullptr;   // HAS-A
    PaymentStrategy* paymentStrategy = nullptr;           // HAS-A

public:
    void setDeliveryFeeStrategy(DeliveryFeeStrategy* d) { deliveryFeeStrategy = d; }
    void setPaymentStrategy(PaymentStrategy* p) { paymentStrategy = p; }

    // Delegates to the chosen strategies, then records the charges on the order.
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

    string getMessage() const { return paymentStrategy->getMessage(); }
};

// ---------------- Wallet top-up (uses the CardPayment strategy) ----------------

// Only a card can add money to the wallet. topUp() takes a CardPayment*, so the compiler
// refuses cash or the wallet itself.
class WalletTopUp {
private:
    string message;

public:
    static constexpr double MIN_AMOUNT = 10.00;
    static constexpr double MAX_AMOUNT = 5000.00;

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
