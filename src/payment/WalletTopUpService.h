#pragma once

#include "payment/PaymentStrategies.h"

namespace quickbite {

class Customer;

/**
 * Adds money to a customer's wallet. Only a card can pay for a top-up.
 *
 * The rule is enforced by the parameter type: topUp() takes a CardPayment, so cash or the wallet
 * itself cannot even be passed in (the compiler refuses). It reuses the CardPayment strategy to
 * charge the card, and only credits the wallet if that charge worked.
 */
class WalletTopUpService {
public:
    static constexpr double MIN_AMOUNT = 10.00;
    static constexpr double MAX_AMOUNT = 5000.00;

    PaymentResult topUp(Customer& customer, CardPayment& card, double amount);
};

}  // namespace quickbite
