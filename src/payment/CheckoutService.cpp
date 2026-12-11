#include "payment/CheckoutService.h"

#include <stdexcept>
#include <utility>

#include "delivery/DeliveryFeeStrategies.h"
#include "order/Order.h"

namespace quickbite {

CheckoutService::CheckoutService() : deliveryFeeStrategy_(std::make_shared<FlatFee>(20.00)) {}

void CheckoutService::setDeliveryFeeStrategy(std::shared_ptr<DeliveryFeeStrategy> strategy) {
    if (!strategy) {
        throw std::invalid_argument("A delivery fee strategy is required.");
    }
    deliveryFeeStrategy_ = std::move(strategy);
}

void CheckoutService::setPaymentStrategy(std::shared_ptr<PaymentStrategy> strategy) {
    paymentStrategy_ = std::move(strategy);
}

double CheckoutService::calculateDeliveryFee(const Order& order) const {
    return deliveryFeeStrategy_->calculateFee(order);
}

double CheckoutService::calculateTotal(const Order& order) const {
    return order.getSubtotal() + calculateDeliveryFee(order);
}

PaymentResult CheckoutService::checkout(Order& order) {
    if (!paymentStrategy_) {
        throw std::logic_error("No payment method selected.");
    }
    double fee = calculateDeliveryFee(order);
    double total = order.getSubtotal() + fee;
    PaymentResult result = paymentStrategy_->pay(total);
    if (result.isSuccess()) {
        order.setCharges(fee, total, paymentStrategy_->getMethodName(), deliveryFeeStrategy_->getDescription());
    }
    return result;
}

}  // namespace quickbite
