#include "console/Demo.h"

#include <iostream>
#include <stdexcept>
using namespace std;

#include "patterns/Composite.h"
#include "patterns/Decorator.h"
#include "patterns/FactoryMethod.h"
#include "patterns/Order.h"
#include "patterns/Singleton.h"
#include "patterns/Strategy.h"
#include "util/Format.h"

// Prints a section heading.
static void title(const string& text) {
    cout << "\n========== " << text << " ==========\n";
}

// Prints an item's description and price.
static void showItem(MenuItem* item) {
    cout << "  " << item->getDescription() << "  $" << fixed2(item->getPrice()) << endl;
}

// Tries to pay for the order and prints the result.
static bool tryToPay(Order* order, DeliveryFeeStrategy* fee, PaymentStrategy* payment) {
    Checkout checkout;
    checkout.setDeliveryFeeStrategy(fee);
    checkout.setPaymentStrategy(payment);
    bool ok = checkout.checkout(order);
    cout << "  " << payment->getName() << ": " << (ok ? "OK - " : "FAILED - ") << checkout.getMessage() << endl;
    return ok;
}

// Shows each pattern in order and prints what happens.
void runDemo(vector<Customer*>& customers) {
    // ------------------------------------------------------------------ 1
    title("1. FACTORY METHOD");
    cout << "The screens ask a factory for a dish; the factory decides which class to create.\n";
    MainCourseFactory mains;
    DrinkFactory drinks;
    MenuFactory* factory = &mains;   // used through the base class pointer

    MenuItem* burger = factory->orderItem("B1");
    showItem(burger);
    MenuItem* juice = drinks.orderItem("D2");
    showItem(juice);
    MenuItem* unknown = factory->orderItem("Z9");
    cout << "  orderItem(\"Z9\") -> " << (unknown == nullptr ? "nullptr (unknown code)" : "a dish") << endl;

    // ------------------------------------------------------------------ 2
    title("2. DECORATOR");
    cout << "Each topping wraps the item and adds its own price.\n";
    burger = new ExtraCheese(burger);
    showItem(burger);
    burger = new Bacon(burger);
    showItem(burger);
    burger = new LargeSize(burger);   // scales the whole price, toppings too
    showItem(burger);

    // ------------------------------------------------------------------ 3
    title("3. SINGLETON");
    OrderManager* m1 = OrderManager::getInstance();
    OrderManager* m2 = OrderManager::getInstance();
    cout << "  m1 == m2 ? " << (m1 == m2 ? "Yes" : "No") << " (one OrderManager for every screen)\n";
    cout << "  Orders already in it: " << m1->getAllOrders().size() << endl;

    // ------------------------------------------------------------------ 4
    title("4. STRATEGY");
    Customer* laila = new Customer("Laila", "3 Garden City", 6.0, 100.00);
    customers.push_back(laila);
    laila->addToCart(burger);
    laila->addToCart(juice);
    Order* order = new Order(laila, laila->getCart());
    cout << "Laila orders: food " << fixed2(order->getSubtotal()) << ", lives 6 km away, wallet "
         << fixed2(laila->getWalletBalance()) << ".\n";

    cout << "Same order, three delivery fee strategies:\n";
    FlatFee flat(20.00);
    DistanceFee byDistance(5.00, 10.00);
    FreeDeliveryOver freeOver(300.00, 25.00);
    DeliveryFeeStrategy* fees[] = {&flat, &byDistance, &freeOver};
    for (DeliveryFeeStrategy* fee : fees) {
        cout << "  " << fee->getDescription() << " -> fee "
             << fixed2(fee->calculateFee(order->getSubtotal(), laila->getDistanceKm())) << endl;
    }

    cout << "Payment strategies (delivery: flat fee 20.00):\n";
    WalletPayment wallet(laila);
    tryToPay(order, &flat, &wallet);   // fails: not enough money in the wallet
    CardPayment badCard("1234");
    tryToPay(order, &flat, &badCard);  // fails: the card number is too short

    // ------------------------------------------------------------------ 5
    title("5. COMPOSITE");
    cout << "A split payment is made of smaller payments, but Checkout uses it like any other.\n";
    SplitPayment* split1 = new SplitPayment();
    split1->addPart(new WalletPayment(laila), 100.00);
    split1->setRest(new CardPayment("1234"));
    tryToPay(order, &flat, split1);   // the card part fails, so the wallet part is given back
    cout << "  Wallet after the refund: " << fixed2(laila->getWalletBalance()) << endl;
    delete split1;

    SplitPayment* split2 = new SplitPayment();
    split2->addPart(new WalletPayment(laila), 100.00);
    split2->setRest(new CashPayment());
    tryToPay(order, &flat, split2);   // works: 100 from the wallet, the rest in cash
    delete split2;
    laila->emptyCartAfterOrder();

    // ------------------------------------------------------------------ 6
    title("6. OBSERVER");
    cout << "OrderManager registers the observers, then the order notifies them.\n";
    m1->placeOrder(order);
    cout << "  Kitchen queue now has " << m1->getKitchenDisplay()->getQueue().size() << " order(s).\n";
    cout << "  Laila's inbox: " << laila->getInbox().back().message << endl;

    // ------------------------------------------------------------------ 7
    title("7. STATE");
    cout << "The order passes each action to its current state.\n";
    order->next();   // PLACED -> PREPARING
    cout << "  Status: " << order->getStatus() << endl;
    try {
        order->cancel();   // the PREPARING state refuses
    } catch (const runtime_error& e) {
        cout << "  cancel() refused: " << e.what() << endl;
    }
    order->next();   // -> READY_FOR_PICKUP
    order->next();   // -> OUT_FOR_DELIVERY
    order->next();   // -> DELIVERED
    cout << "  Status: " << order->getStatus() << endl;
    try {
        order->next();   // the DELIVERED state refuses
    } catch (const runtime_error& e) {
        cout << "  next() refused: " << e.what() << endl;
    }
    cout << "  Sales report revenue (Observer): " << fixed2(m1->getSalesReport()->getRevenue()) << endl;

    cout << "\nDemo finished. Laila and her order are now in the menus too.\n";
}
