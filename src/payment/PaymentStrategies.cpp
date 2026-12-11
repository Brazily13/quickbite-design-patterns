#include "payment/PaymentStrategies.h"

#include <cctype>

#include "core/Customer.h"
#include "util/Format.h"

namespace quickbite {

// ---------------- Cash ----------------

PaymentResult CashOnDelivery::pay(double amount) {
    return PaymentResult::success("Pay " + fixed2(amount) + " in cash to the driver.");
}

PaymentResult CashOnDelivery::refund(double) {
    return PaymentResult::success("No cash was collected, so there is nothing to give back.");
}

// ---------------- Card (simulated) ----------------

CardPayment::CardPayment(const std::string& cardNumber) {
    for (char c : cardNumber) {
        if (!std::isspace(static_cast<unsigned char>(c)) && c != '-') {
            digits_ += c;
        }
    }
}

bool CardPayment::isValid() const {
    if (digits_.size() != 16) return false;
    for (char c : digits_) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

std::string CardPayment::getMaskedNumber() const {
    return isValid() ? "**** " + digits_.substr(12) : "card";
}

PaymentResult CardPayment::pay(double amount) {
    if (!isValid()) {
        return PaymentResult::failure("card number must have 16 digits.");
    }
    return PaymentResult::success("Charged " + fixed2(amount) + " to card " + getMaskedNumber() + " (simulated).");
}

PaymentResult CardPayment::refund(double amount) {
    return PaymentResult::success("Refunded " + fixed2(amount) + " to card " + getMaskedNumber() + " (simulated).");
}

// ---------------- Wallet ----------------

PaymentResult WalletPayment::pay(double amount) {
    if (!customer_.deductFromWallet(amount)) {
        return PaymentResult::failure("insufficient wallet balance (" + fixed2(customer_.getWalletBalance())
                                      + " available).");
    }
    return PaymentResult::success("Paid " + fixed2(amount) + " from wallet. New balance: "
                                  + fixed2(customer_.getWalletBalance()) + ".");
}

PaymentResult WalletPayment::refund(double amount) {
    customer_.addToWallet(amount);
    return PaymentResult::success("Returned " + fixed2(amount) + " to the wallet. Balance: "
                                  + fixed2(customer_.getWalletBalance()) + ".");
}

}  // namespace quickbite
