#include "patterns/SeedData.h"

#include "patterns/Decorator.h"
#include "patterns/FactoryMethod.h"
#include "patterns/Order.h"
#include "patterns/Singleton.h"
#include "patterns/Strategy.h"

// Pays for the order, places it, then moves it forward `steps` times.
static Order* placeSampleOrder(Customer* customer, vector<MenuItem*> items, DeliveryFeeStrategy* fee,
                               PaymentStrategy* payment, int steps) {
    Order* order = new Order(customer, items);
    Checkout checkout;
    checkout.setDeliveryFeeStrategy(fee);
    checkout.setPaymentStrategy(payment);
    checkout.checkout(order);
    delete fee;
    delete payment;

    OrderManager::getInstance()->placeOrder(order);
    for (int i = 0; i < steps; i++) {
        order->next();
    }
    return order;
}

// Creates the sample customers and their orders.
void loadSeedData(vector<Customer*>& customers) {
    Customer* ahmed = new Customer("Ahmed", "12 Nile St.", 4.0, 150.00);
    Customer* sara = new Customer("Sara", "5 Tahrir Sq.", 2.0, 500.00);
    Customer* omar = new Customer("Omar", "88 Corniche Rd.", 9.0, 0.00);
    customers.push_back(ahmed);
    customers.push_back(sara);
    customers.push_back(omar);

    MainCourseFactory mains;
    SideFactory sides;
    DrinkFactory drinks;
    DessertFactory desserts;

    // Delivered yesterday: paid by card, free delivery (subtotal over 300)
    placeSampleOrder(sara,
                     {new Bacon(mains.orderItem("B2")), new Bacon(mains.orderItem("B2")),
                      new LargeSize(sides.orderItem("F1")), drinks.orderItem("D2")},
                     new FreeDeliveryOver(300.00, 25.00), new CardPayment("4242 4242 4242 4242"), 4);

    // Cancelled right after ordering
    Order* cancelled = placeSampleOrder(omar, {desserts.orderItem("K2")}, new FlatFee(20.00), new CashPayment(), 0);
    cancelled->cancel();

    // Ready and waiting for a driver
    placeSampleOrder(omar, {new Jalapenos(mains.orderItem("S1")), sides.orderItem("F1"), drinks.orderItem("D1")},
                     new DistanceFee(5.00, 10.00), new CashPayment(), 2);

    // In the kitchen right now, paid from the wallet
    placeSampleOrder(sara, {new LargeSize(new ExtraCheese(mains.orderItem("P1"))), drinks.orderItem("D1")},
                     new FlatFee(20.00), new WalletPayment(sara), 1);
}
