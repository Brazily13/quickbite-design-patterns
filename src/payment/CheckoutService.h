#pragma once

#include <memory>

#include "delivery/DeliveryFeeStrategy.h"
#include "payment/PaymentStrategy.h"

namespace quickbite {

class Order;

/**
 * Strategy pattern - CONTEXT.
 *
 * Uses two strategies chosen at runtime: one for the delivery fee, one for payment.
 * Checkout never checks "which method is this?", so new methods need no change here.
 */
class CheckoutService {
public:
    CheckoutService();   // starts with a flat 20.00 delivery fee

    void setDeliveryFeeStrategy(std::shared_ptr<DeliveryFeeStrategy> strategy);
    void setPaymentStrategy(std::shared_ptr<PaymentStrategy> strategy);

    double calculateDeliveryFee(const Order& order) const;
    double calculateTotal(const Order& order) const;

    /** Charges the order. On success the fee, total and payment method are recorded on the order. */
    PaymentResult checkout(Order& order);

private:
    std::shared_ptr<DeliveryFeeStrategy> deliveryFeeStrategy_;
    std::shared_ptr<PaymentStrategy> paymentStrategy_;
};

}  // namespace quickbite
