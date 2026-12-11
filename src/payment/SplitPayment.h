#pragma once

#include <memory>
#include <string>
#include <vector>

#include "payment/PaymentStrategy.h"

namespace quickbite {

/**
 * Composite pattern - COMPOSITE.
 *
 * A payment made of other payments, e.g. "100.00 from the wallet, the rest in cash".
 * It is a PaymentStrategy itself, so CheckoutService uses it exactly like a single method and
 * did not change at all. Its parts are the leaves (CashOnDelivery, CardPayment, WalletPayment),
 * or even other SplitPayments.
 *
 * If one part fails, the parts that were already charged are refunded, so the customer never
 * loses wallet money on a payment that did not go through.
 */
class SplitPayment : public PaymentStrategy {
public:
    /** Adds a part that pays a fixed amount, e.g. the wallet share. Parts are paid in order. */
    void addPart(std::shared_ptr<PaymentStrategy> part, double amount);

    /** The part that pays whatever is left after the fixed parts, e.g. cash or card. */
    void setRest(std::shared_ptr<PaymentStrategy> rest);

    PaymentResult pay(double amount) override;
    PaymentResult refund(double amount) override;

    /** The names of the parts, e.g. "Wallet + Cash" (only the parts that were really used). */
    std::string getMethodName() const override;

private:
    struct Share {
        std::shared_ptr<PaymentStrategy> method;
        double amount;
    };

    std::vector<Share> fixedParts_;
    std::shared_ptr<PaymentStrategy> rest_;
    std::vector<Share> paid_;   // what was charged by the last successful (or partial) pay()
};

}  // namespace quickbite
