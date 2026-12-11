#include "payment/SplitPayment.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "util/Format.h"

namespace quickbite {

void SplitPayment::addPart(std::shared_ptr<PaymentStrategy> part, double amount) {
    if (!part) {
        throw std::invalid_argument("A payment part needs a payment method.");
    }
    if (!(amount >= 0)) {
        throw std::invalid_argument("A payment part cannot be negative.");
    }
    fixedParts_.push_back(Share{std::move(part), roundToCents(amount)});
}

void SplitPayment::setRest(std::shared_ptr<PaymentStrategy> rest) {
    rest_ = std::move(rest);
}

PaymentResult SplitPayment::pay(double amount) {
    paid_.clear();

    double fixedTotal = 0;
    for (const Share& part : fixedParts_) fixedTotal += part.amount;
    if (fixedTotal > amount + 0.005) {
        return PaymentResult::failure("the parts add up to " + fixed2(fixedTotal) + ", more than the total "
                                      + fixed2(amount) + ".");
    }
    double rest = roundToCents(amount - fixedTotal);
    if (rest > 0 && !rest_) {
        return PaymentResult::failure("nothing was chosen to pay the remaining " + fixed2(rest) + ".");
    }

    // Which children pay how much: the fixed parts first, then the rest.
    std::vector<Share> plan;
    for (const Share& part : fixedParts_) {
        if (part.amount > 0) plan.push_back(part);
    }
    if (rest > 0) plan.push_back(Share{rest_, rest});

    std::string receipt;
    for (const Share& share : plan) {
        PaymentResult result = share.method->pay(share.amount);   // each child pays its share
        if (!result.isSuccess()) {
            double alreadyPaid = 0;
            for (const Share& done : paid_) alreadyPaid += done.amount;
            std::string message = result.getMessage();
            if (alreadyPaid > 0) {
                message += " " + refund(alreadyPaid).getMessage();   // undo the parts already charged
            }
            return PaymentResult::failure(message);
        }
        paid_.push_back(share);
        receipt += (receipt.empty() ? "" : " ") + result.getMessage();
    }
    return PaymentResult::success(receipt);
}

PaymentResult SplitPayment::refund(double amount) {
    // Give money back starting with the part that was charged last.
    std::string receipt;
    double left = roundToCents(amount);
    while (left > 0 && !paid_.empty()) {
        Share& last = paid_.back();
        double part = std::min(left, last.amount);
        PaymentResult result = last.method->refund(part);
        receipt += (receipt.empty() ? "" : " ") + result.getMessage();
        left = roundToCents(left - part);
        last.amount = roundToCents(last.amount - part);
        if (last.amount <= 0) paid_.pop_back();
    }
    return PaymentResult::success(receipt);
}

std::string SplitPayment::getMethodName() const {
    std::vector<std::string> names;
    if (!paid_.empty()) {
        for (const Share& share : paid_) names.push_back(share.method->getMethodName());
    } else {
        for (const Share& part : fixedParts_) names.push_back(part.method->getMethodName());
        if (rest_) names.push_back(rest_->getMethodName());
    }
    std::string joined;
    for (const std::string& name : names) {
        joined += (joined.empty() ? "" : " + ") + name;
    }
    return joined.empty() ? "Split" : joined;
}

}  // namespace quickbite
