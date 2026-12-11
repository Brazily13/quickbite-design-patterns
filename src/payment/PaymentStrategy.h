#pragma once

#include <string>
#include <utility>

namespace quickbite {

/** Outcome of a payment attempt: success flag plus a message for the user. */
class PaymentResult {
public:
    static PaymentResult success(std::string message) { return PaymentResult(true, std::move(message)); }
    static PaymentResult failure(std::string message) { return PaymentResult(false, std::move(message)); }

    bool isSuccess() const               { return success_; }
    const std::string& getMessage() const { return message_; }

private:
    PaymentResult(bool success, std::string message) : success_(success), message_(std::move(message)) {}

    bool success_;
    std::string message_;
};

/**
 * Strategy pattern - STRATEGY interface for paying an order.
 * Composite pattern - COMPONENT: SplitPayment is a PaymentStrategy made of other PaymentStrategies.
 */
class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;
    virtual PaymentResult pay(double amount) = 0;
    /** Gives back money that pay() took, e.g. when another part of a split payment fails. */
    virtual PaymentResult refund(double amount) = 0;
    /** Short name used on receipts and in the sales report, e.g. "Cash", "Card", "Wallet". */
    virtual std::string getMethodName() const = 0;
};

}  // namespace quickbite
