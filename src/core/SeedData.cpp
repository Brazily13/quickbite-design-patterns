#include "core/SeedData.h"

#include <stdexcept>
#include <utility>

#include "core/OrderManager.h"
#include "delivery/DeliveryFeeStrategies.h"
#include "menu/addons/FixedPriceAddOns.h"
#include "menu/addons/LargeSize.h"
#include "menu/factory/CategoryFactories.h"
#include "payment/CheckoutService.h"
#include "payment/PaymentStrategies.h"

namespace quickbite {

namespace {

Order& place(Customer& customer, std::vector<MenuItemPtr> items, std::shared_ptr<DeliveryFeeStrategy> fee,
             std::shared_ptr<PaymentStrategy> payment, int stepsForward) {
    auto order = std::make_unique<Order>(customer, std::move(items));
    CheckoutService checkout;
    checkout.setDeliveryFeeStrategy(std::move(fee));
    checkout.setPaymentStrategy(std::move(payment));
    PaymentResult result = checkout.checkout(*order);
    if (!result.isSuccess()) {
        throw std::logic_error("Seed order failed: " + result.getMessage());
    }
    Order& placed = OrderManager::getInstance().placeOrder(std::move(order));
    for (int i = 0; i < stepsForward; i++) {
        placed.next();
    }
    return placed;
}

}  // namespace

void SeedData::load(std::vector<std::unique_ptr<Customer>>& customers) {
    customers.push_back(std::make_unique<Customer>("Ahmed", "12 Nile St.", 4.0, 150.00));
    customers.push_back(std::make_unique<Customer>("Sara", "5 Tahrir Sq.", 2.0, 500.00));
    customers.push_back(std::make_unique<Customer>("Omar", "88 Corniche Rd.", 9.0, 0.00));
    Customer& sara = *customers[1];
    Customer& omar = *customers[2];

    MainCourseFactory mains;
    SideFactory sides;
    DrinkFactory drinks;
    DessertFactory desserts;

    // Delivered yesterday: paid by card, free delivery (subtotal over 300)
    place(sara,
          {std::make_shared<Bacon>(mains.orderItem("B2")),
           std::make_shared<Bacon>(mains.orderItem("B2")),
           std::make_shared<LargeSize>(sides.orderItem("F1")),
           drinks.orderItem("D2")},
          std::make_shared<FreeAboveThreshold>(300.00, 25.00),
          std::make_shared<CardPayment>("4242 4242 4242 4242"), 4);

    // Cancelled right after ordering
    place(omar, {desserts.orderItem("K2")},
          std::make_shared<FlatFee>(20.00), std::make_shared<CashOnDelivery>(), 0)
        .cancel();

    // Ready and waiting for a driver
    place(omar,
          {std::make_shared<Jalapenos>(mains.orderItem("S1")),
           sides.orderItem("F1"),
           drinks.orderItem("D1")},
          std::make_shared<DistanceBasedFee>(5.00, 10.00), std::make_shared<CashOnDelivery>(), 2);

    // In the kitchen right now, paid from wallet
    place(sara,
          {std::make_shared<LargeSize>(std::make_shared<ExtraCheese>(mains.orderItem("P1"))),
           drinks.orderItem("D1")},
          std::make_shared<FlatFee>(20.00), std::make_shared<WalletPayment>(sara), 1);
}

}  // namespace quickbite
