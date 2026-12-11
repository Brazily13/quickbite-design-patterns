#include "payment/WalletTopUpService.h"

#include "core/Customer.h"
#include "util/Format.h"

namespace quickbite {

PaymentResult WalletTopUpService::topUp(Customer& customer, CardPayment& card, double amount) {
    if (!(amount >= MIN_AMOUNT && amount <= MAX_AMOUNT)) {
        return PaymentResult::failure("a top-up must be from " + money(MIN_AMOUNT) + " to " + money(MAX_AMOUNT) + ".");
    }
    PaymentResult charge = card.pay(amount);   // the card strategy does the charging
    if (!charge.isSuccess()) {
        return charge;
    }
    customer.addToWallet(amount);
    customer.addNotification("Wallet topped up with " + fixed2(amount) + " by card " + card.getMaskedNumber()
                             + ". New balance: " + fixed2(customer.getWalletBalance()) + ".");
    return PaymentResult::success(charge.getMessage() + " Added to " + customer.getName()
                                  + "'s wallet. New balance: " + fixed2(customer.getWalletBalance()) + ".");
}

}  // namespace quickbite
