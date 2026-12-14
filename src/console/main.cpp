// QuickBite, console version: numbered menus for the Customer, Kitchen, Driver and Admin,
// plus a full demo of the seven patterns.
//
// Run with --demo to run only the demo and exit.

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

#include "console/Demo.h"
#include "patterns/Composite.h"
#include "patterns/Decorator.h"
#include "patterns/FactoryMethod.h"
#include "patterns/Order.h"
#include "patterns/SeedData.h"
#include "patterns/Singleton.h"
#include "patterns/Strategy.h"
#include "util/Format.h"

// =============================================================================================
// Observer pattern: one more Concrete Observer, added without changing Order.
// It prints every status change as it happens.
// =============================================================================================
class LiveFeed : public OrderObserver {
public:
    void update(Order* order) override {
        cout << "  [Live feed] Order #" << order->getId() << " (" << order->getCustomer()->getName()
             << ") is now " << order->getStatus() << endl;
    }
};

vector<Customer*> customers;
vector<MenuFactory*> menu;   // one factory per category
LiveFeed liveFeed;

// ---------------- Reading input ----------------

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        cout << endl;
        return "";   // end of input: act as if the user typed nothing
    }
    return trimmed(line);
}

// A whole number, or -1 if the text is not a number. Empty input (or end of input) counts as 0.
int readNumber(const string& prompt) {
    string text = readLine(prompt);
    if (text.empty()) return 0;
    try {
        size_t used = 0;
        int value = stoi(text, &used);
        return used == text.size() ? value : -1;
    } catch (...) {
        return -1;
    }
}

double readAmount(const string& prompt) {
    string text = readLine(prompt);
    try {
        return stod(text);
    } catch (...) {
        return -1;
    }
}

// ---------------- Printing ----------------

void printOrder(Order* order) {
    cout << "  #" << order->getId() << "  " << left << setw(18) << order->getStatus() << right
         << "  " << order->getCustomer()->getName() << "  total " << fixed2(order->getTotal())
         << "  (" << order->getPaymentMethod() << ")\n";
    for (MenuItem* item : order->getItems()) {
        cout << "      - " << item->getDescription() << endl;
    }
}

void printCart(Customer* customer) {
    const vector<MenuItem*>& cart = customer->getCart();
    if (cart.empty()) {
        cout << "  Your cart is empty.\n";
        return;
    }
    for (int i = 0; i < (int)cart.size(); i++) {
        cout << "  " << i + 1 << ". " << cart[i]->getDescription() << "  " << fixed2(cart[i]->getPrice()) << endl;
    }
    cout << "  Subtotal: " << fixed2(customer->getCartSubtotal()) << endl;
}

// =============================================================================================
// Customer
// =============================================================================================

// Factory Method + Decorator: pick a dish from a factory, then wrap it in toppings.
void browseMenu(Customer* customer) {
    cout << "\n--- Menu ---\n";
    for (int i = 0; i < (int)menu.size(); i++) {
        cout << i + 1 << ". " << menu[i]->getCategoryName() << endl;
    }
    int choice = readNumber("Choose a category (0 = back): ");
    if (choice < 1 || choice > (int)menu.size()) return;
    MenuFactory* factory = menu[choice - 1];

    cout << "\n--- " << factory->getCategoryName() << " ---\n";
    for (const string& code : factory->getItemCodes()) {
        MenuItem* dish = factory->orderItem(code);   // the factory creates the dish
        cout << "  " << code << "  " << left << setw(20) << dish->getName() << right << fixed2(dish->getPrice()) << endl;
        delete dish;
    }
    string code = readLine("Enter an item code (0 = back): ");
    if (code.empty() || code == "0") return;
    MenuItem* item = factory->orderItem(code);
    if (item == nullptr) {
        cout << "Unknown item code '" << code << "' in " << factory->getCategoryName() << ".\n";
        return;
    }

    vector<string> toppings = factory->getToppings();
    while (true) {
        cout << "\n  Now: " << item->getDescription() << "  " << fixed2(item->getPrice()) << endl;
        cout << "  Toppings:\n";
        for (int i = 0; i < (int)toppings.size(); i++) {
            cout << "    " << i + 1 << ". " << toppings[i] << "  " << ToppingFactory::getPriceText(toppings[i]) << endl;
        }
        int t = readNumber("  Add a topping (0 = done): ");
        if (t < 1 || t > (int)toppings.size()) break;
        item = ToppingFactory::addTopping(toppings[t - 1], item);   // wrap in one more decorator
    }
    customer->addToCart(item);
    cout << "Added to cart: " << item->getDescription() << " (" << fixed2(item->getPrice()) << ")\n";
}

void viewCart(Customer* customer) {
    cout << "\n--- Your cart ---\n";
    printCart(customer);
    if (customer->getCart().empty()) return;
    int n = readNumber("Item number to remove (0 = back): ");
    if (n >= 1 && n <= (int)customer->getCart().size()) {
        customer->removeFromCart(n - 1);
        cout << "Removed.\n";
    }
}

// Strategy + Composite: choose the delivery rule and how to pay.
void checkout(Customer* customer) {
    cout << "\n--- Checkout ---\n";
    printCart(customer);
    if (customer->getCart().empty()) return;

    // Delivery fee strategy
    FlatFee flat(20.00);
    DistanceFee byDistance(5.00, 10.00);
    FreeDeliveryOver freeOver(300.00, 25.00);
    DeliveryFeeStrategy* fees[] = {&flat, &byDistance, &freeOver};
    double subtotal = customer->getCartSubtotal();
    cout << "Delivery rule:\n";
    for (int i = 0; i < 3; i++) {
        cout << "  " << i + 1 << ". " << fees[i]->getDescription() << "  -> fee "
             << fixed2(fees[i]->calculateFee(subtotal, customer->getDistanceKm())) << endl;
    }
    int f = readNumber("Choose (0 = back): ");
    if (f < 1 || f > 3) return;
    DeliveryFeeStrategy* fee = fees[f - 1];
    double total = subtotal + fee->calculateFee(subtotal, customer->getDistanceKm());
    cout << "Total to pay: " << fixed2(total) << endl;

    // Payment strategy
    cout << "Payment:\n  1. Cash on delivery\n  2. Card\n  3. Wallet (balance " << fixed2(customer->getWalletBalance())
         << ")\n  4. Wallet + cash/card\n";
    int p = readNumber("Choose (0 = back): ");
    PaymentStrategy* payment = nullptr;
    if (p == 1) {
        payment = new CashPayment();
    } else if (p == 2) {
        payment = new CardPayment(readLine("Card number (16 digits, test: 4242 4242 4242 4242): "));
    } else if (p == 3) {
        payment = new WalletPayment(customer);
    } else if (p == 4) {   // Composite: a wallet part plus a cash or card part
        double amount = readAmount("Amount from the wallet: ");
        if (amount <= 0 || amount > customer->getWalletBalance() || amount > total) {
            cout << "The wallet amount must be more than 0 and at most "
                 << fixed2(min(customer->getWalletBalance(), total)) << ".\n";
            return;
        }
        SplitPayment* split = new SplitPayment();
        split->addPart(new WalletPayment(customer), amount);
        int rest = readNumber("Pay the rest by  1. Cash  2. Card: ");
        if (rest == 2) {
            split->setRest(new CardPayment(readLine("Card number: ")));
        } else {
            split->setRest(new CashPayment());
        }
        payment = split;
    } else {
        return;
    }

    Order* order = new Order(customer, customer->getCart());
    Checkout checkout;
    checkout.setDeliveryFeeStrategy(fee);
    checkout.setPaymentStrategy(payment);
    if (checkout.checkout(order)) {
        customer->emptyCartAfterOrder();
        OrderManager::getInstance()->placeOrder(order);
        cout << "Order #" << order->getId() << " placed! " << checkout.getMessage() << endl;
    } else {
        cout << "Payment failed: " << checkout.getMessage() << " Your cart is unchanged.\n";
        delete order;
    }
    delete payment;
}

// State: the order's current state decides whether cancelling is allowed.
void cancelOrder(Customer* customer) {
    int id = readNumber("Order number to cancel (0 = back): ");
    Order* order = OrderManager::getInstance()->findById(id);
    if (order == nullptr || order->getCustomer() != customer) {
        if (id != 0) cout << "You have no order #" << id << ".\n";
        return;
    }
    try {
        order->cancel();
        cout << "Order #" << id << " cancelled.\n";
    } catch (const runtime_error& e) {
        cout << e.what() << endl;
    }
}

void myOrders(Customer* customer) {
    cout << "\n--- My orders ---\n";
    vector<Order*> orders = OrderManager::getInstance()->getOrdersFor(customer);
    if (orders.empty()) cout << "  No orders yet.\n";
    for (Order* order : orders) printOrder(order);
}

void notifications(Customer* customer) {
    cout << "\n--- Notifications ---\n";
    if (customer->getInbox().empty()) cout << "  No notifications yet.\n";
    for (const Notification& n : customer->getInbox()) {
        cout << "  " << n.time << "  " << (n.read ? "" : "[new] ") << n.message << endl;
    }
    customer->markAllRead();
}

void topUp(Customer* customer) {
    cout << "\n--- Top up wallet (card only) ---\n";
    double amount = readAmount("Amount (" + money(WalletTopUp::MIN_AMOUNT) + " to " + money(WalletTopUp::MAX_AMOUNT) + "): ");
    CardPayment card(readLine("Card number: "));
    WalletTopUp service;
    if (service.topUp(customer, &card, amount)) {
        cout << service.getMessage() << endl;
    } else {
        cout << "Top-up failed: " << service.getMessage() << endl;
    }
}

void customerMenu(Customer* customer) {
    while (true) {
        cout << "\n=== " << customer->getName() << "  (wallet " << fixed2(customer->getWalletBalance()) << ", cart "
             << customer->getCart().size() << ", unread " << customer->getUnreadCount() << ") ===\n"
             << "1. Browse menu and add to cart\n"
             << "2. View cart\n"
             << "3. Checkout\n"
             << "4. My orders\n"
             << "5. Cancel an order\n"
             << "6. Notifications\n"
             << "7. Top up wallet\n"
             << "0. Back\n";
        int choice = readNumber("Choose: ");
        if (choice == 0) return;
        if (choice == 1) browseMenu(customer);
        else if (choice == 2) viewCart(customer);
        else if (choice == 3) checkout(customer);
        else if (choice == 4) myOrders(customer);
        else if (choice == 5) cancelOrder(customer);
        else if (choice == 6) notifications(customer);
        else if (choice == 7) topUp(customer);
        else cout << "Please choose a number from the menu.\n";
    }
}

Customer* newCustomer() {
    string name = readLine("Name: ");
    string address = readLine("Delivery address: ");
    double km = readAmount("Distance in km: ");
    if (name.empty() || address.empty() || km <= 0) {
        cout << "Name, address and a distance above 0 are all needed.\n";
        return nullptr;
    }
    Customer* customer = new Customer(name, address, km, 0.00);   // wallets start empty
    customers.push_back(customer);
    cout << "Welcome, " << name << "! Top up your wallet from the customer menu (option 7).\n";
    return customer;
}

void chooseCustomer() {
    cout << "\n--- Who are you? ---\n";
    for (int i = 0; i < (int)customers.size(); i++) {
        cout << i + 1 << ". " << customers[i]->getName() << endl;
    }
    cout << customers.size() + 1 << ". New customer\n";
    int choice = readNumber("Choose (0 = back): ");
    Customer* customer = nullptr;
    if (choice >= 1 && choice <= (int)customers.size()) customer = customers[choice - 1];
    else if (choice == (int)customers.size() + 1) customer = newCustomer();
    if (customer != nullptr) customerMenu(customer);
}

// =============================================================================================
// Kitchen and Driver: their lists are kept up to date by observers
// =============================================================================================

// Moves one order of the list forward (State pattern: the order's state decides the next step).
void moveForward(const vector<Order*>& list) {
    int id = readNumber("Order number to move forward (0 = back): ");
    for (Order* order : list) {
        if (order->getId() == id) {
            order->next();
            return;
        }
    }
    if (id != 0) cout << "Order #" << id << " is not on this list.\n";
}

void kitchenMenu() {
    cout << "\n=== Kitchen (list kept by the KitchenDisplay observer) ===\n";
    vector<Order*> queue = OrderManager::getInstance()->getKitchenDisplay()->getQueue();
    if (queue.empty()) {
        cout << "  Nothing to cook.\n";
        return;
    }
    for (Order* order : queue) printOrder(order);
    moveForward(queue);
}

void driverMenu() {
    cout << "\n=== Driver (list kept by the DriverDispatcher observer) ===\n";
    vector<Order*> pickups = OrderManager::getInstance()->getDriverDispatcher()->getPickups();
    if (pickups.empty()) {
        cout << "  Nothing to deliver.\n";
        return;
    }
    for (Order* order : pickups) {
        printOrder(order);
        cout << "      to " << order->getCustomer()->getAddress() << " (" << order->getCustomer()->getDistanceKm()
             << " km)\n";
    }
    moveForward(pickups);
}

void adminMenu() {
    OrderManager* manager = OrderManager::getInstance();
    SalesReport* report = manager->getSalesReport();
    cout << "\n=== Admin (numbers kept by the SalesReport observer) ===\n"
         << "  Orders: " << manager->getAllOrders().size() << ", active: " << manager->countActive()
         << ", delivered: " << report->getDeliveredCount() << ", cancelled: " << report->getCancelledCount() << endl
         << "  Revenue: " << fixed2(report->getRevenue()) << endl;
    for (auto& entry : report->getRevenueByPayment()) {
        cout << "    " << entry.first << ": " << fixed2(entry.second) << endl;
    }
    cout << "All orders:\n";
    for (Order* order : manager->getAllOrders()) printOrder(order);
}

// =============================================================================================

int main(int argc, char* argv[]) {
    menu.push_back(new MainCourseFactory());
    menu.push_back(new SideFactory());
    menu.push_back(new DrinkFactory());
    menu.push_back(new DessertFactory());
    loadSeedData(customers);
    OrderManager::getInstance()->addObserverToAllOrders(&liveFeed);   // from now on, print every change

    if (argc > 1 && string(argv[1]) == "--demo") {
        runDemo(customers);
        return 0;
    }

    cout << "Welcome to QuickBite!\n";
    while (true) {
        cout << "\n===== QuickBite =====\n"
             << "1. Customer\n"
             << "2. Kitchen\n"
             << "3. Driver\n"
             << "4. Admin\n"
             << "5. Run the full demo (all 7 patterns)\n"
             << "0. Exit\n";
        int choice = readNumber("Choose: ");
        if (choice == 0) break;
        if (choice == 1) chooseCustomer();
        else if (choice == 2) kitchenMenu();
        else if (choice == 3) driverMenu();
        else if (choice == 4) adminMenu();
        else if (choice == 5) runDemo(customers);
        else cout << "Please choose a number from the menu.\n";
    }
    cout << "Goodbye!\n";
    return 0;
}
