#include <algorithm>
#include <climits>
#include <stdexcept>

#include "console/ConsoleScreens.h"
#include "console/ConsoleUtils.h"
#include "core/Customer.h"
#include "core/OrderManager.h"
#include "delivery/DeliveryFeeStrategies.h"
#include "menu/factory/MenuCategoryFactory.h"
#include "payment/CheckoutService.h"
#include "payment/PaymentStrategies.h"
#include "payment/SplitPayment.h"
#include "payment/WalletTopUpService.h"
#include "util/Format.h"

namespace quickbite {
namespace console {

CustomerScreen::CustomerScreen(Customer& customer, const std::vector<std::unique_ptr<MenuCategoryFactory>>& categories)
    : customer_(customer), categories_(categories), manager_(OrderManager::getInstance()) {}

void CustomerScreen::show() {
    while (true) {
        header("CUSTOMER: " + customer_.getName());
        println("1) Browse menu & add items");
        println("2) View cart (" + std::to_string(customer_.getCart().size()) + " items)");
        println("3) Checkout");
        println("4) Track my orders");
        println("5) Notifications (" + std::to_string(customer_.getUnreadCount()) + " new)");
        println("6) Cancel an order");
        println("7) Top up wallet (card only, balance " + money(customer_.getWalletBalance()) + ")");
        println("0) Back");
        switch (readInt("Select", 0, 7)) {
            case 1: browseMenu(); break;
            case 2: viewCart(); break;
            case 3: checkout(); break;
            case 4: trackOrders(); break;
            case 5: showNotifications(); break;
            case 6: cancelOrder(); break;
            case 7: topUpWallet(); break;
            default: return;
        }
    }
}

// ---------------- Factory Method ----------------

void CustomerScreen::browseMenu() {
    while (true) {
        header("MENU CATEGORIES");
        for (std::size_t i = 0; i < categories_.size(); i++) {
            println(std::to_string(i + 1) + ") " + categories_[i]->getCategoryName());
        }
        println("0) Back");
        int choice = readInt("Select", 0, static_cast<int>(categories_.size()));
        if (choice == 0) return;
        browseCategory(*categories_[static_cast<std::size_t>(choice - 1)]);
    }
}

void CustomerScreen::browseCategory(const MenuCategoryFactory& factory) {
    while (true) {
        header("MENU: " + factory.getCategoryName());
        println(pad("CODE", 6) + pad("ITEM", 30) + padLeft("PRICE", 10));
        for (const auto& entry : factory.getMenu()) {
            println(pad(entry.first, 6) + pad(entry.second->getName(), 30)
                    + padLeft(money(entry.second->getPrice()), 10));
        }
        line();
        std::string code = readLine("Enter code to add (0 = back)");
        if (code == "0") return;
        try {
            MenuItemPtr item = factory.orderItem(code);      // the factory decides the concrete class
            item = customize(item, factory.getAddOns());    // only add-ons that fit this category
            customer_.getCart().add(item);
            success("Added: " + item->getDescription() + "  " + money(item->getPrice()));
        } catch (const std::invalid_argument& e) {
            error(e.what());
        }
    }
}

// ---------------- Decorator ----------------

MenuItemPtr CustomerScreen::customize(MenuItemPtr item, const std::vector<AddOn>& addOns) {
    while (true) {
        header("CUSTOMIZE: " + item->getName());
        println("Current: " + bold(item->getDescription()) + "  " + money(item->getPrice()));
        line();
        for (std::size_t i = 0; i < addOns.size(); i++) {
            println(std::to_string(i + 1) + ") " + pad(getLabel(addOns[i]), 18) + getPriceText(addOns[i]));
        }
        println("0) Done - add to cart");
        int choice = readInt("Select", 0, static_cast<int>(addOns.size()));
        if (choice == 0) return item;
        item = applyTo(addOns[static_cast<std::size_t>(choice - 1)], item);   // wrap in one more decorator
    }
}

// ---------------- Cart ----------------

void CustomerScreen::viewCart() {
    Cart& cart = customer_.getCart();
    while (true) {
        header("CART");
        if (cart.isEmpty()) {
            println("Your cart is empty.");
            pause();
            return;
        }
        int width = printItems(cart.getItems());
        line();
        println(pad("Subtotal", width) + padLeft(money(cart.getSubtotal()), 10));
        blank();
        println("1) Remove an item   2) Clear cart   0) Back");
        int choice = readInt("Select", 0, 2);
        if (choice == 0) return;
        if (choice == 1) {
            int index = readInt("Item number", 1, static_cast<int>(cart.size()));
            MenuItemPtr removed = cart.remove(static_cast<std::size_t>(index - 1));
            success("Removed: " + removed->getDescription());
        } else {
            cart.clear();
            success("Cart cleared.");
        }
    }
}

// ---------------- Strategy ----------------

void CustomerScreen::checkout() {
    Cart& cart = customer_.getCart();
    if (cart.isEmpty()) {
        error("Your cart is empty. Add something from the menu first.");
        return;
    }
    auto order = std::make_unique<Order>(customer_, cart.getItems());
    CheckoutService checkout;

    header("CHECKOUT");
    int width = printItems(order->getItems());
    line();
    println(pad("Subtotal", width) + padLeft(money(order->getSubtotal()), 10));

    // 1) Delivery fee strategy
    std::vector<std::shared_ptr<DeliveryFeeStrategy>> feeOptions = {
        std::make_shared<FlatFee>(20.00),
        std::make_shared<DistanceBasedFee>(5.00, 10.00),
        std::make_shared<FreeAboveThreshold>(300.00, 25.00)};
    blank();
    println("Delivery to " + customer_.getAddress() + " (" + decimal(customer_.getDistanceKm()) + " km)");
    for (std::size_t i = 0; i < feeOptions.size(); i++) {
        const DeliveryFeeStrategy& option = *feeOptions[i];
        println(std::to_string(i + 1) + ") " + pad(option.getDescription(), 34)
                + "-> " + padLeft(money(option.calculateFee(*order)), 8));
    }
    int feeChoice = readInt("Delivery option", 1, static_cast<int>(feeOptions.size()));
    checkout.setDeliveryFeeStrategy(feeOptions[static_cast<std::size_t>(feeChoice - 1)]);
    println(pad("Delivery fee", width) + padLeft(money(checkout.calculateDeliveryFee(*order)), 10));
    println(bold(pad("TOTAL", width) + padLeft(money(checkout.calculateTotal(*order)), 10)));

    // 2) Payment strategy (retry until one works or the customer gives up)
    while (true) {
        blank();
        println("Pay with:");
        println("1) Cash on delivery");
        println("2) Card");
        println("3) Wallet (balance " + money(customer_.getWalletBalance()) + ")");
        println("4) Part from wallet, the rest by cash or card");
        println("0) Cancel checkout");
        int choice = readInt("Select", 0, 4);
        if (choice == 0) {
            println("Checkout cancelled. Your cart is unchanged.");
            return;
        }
        std::shared_ptr<PaymentStrategy> payment = createPayment(choice, checkout.calculateTotal(*order));
        if (!payment) {
            continue;   // e.g. the wallet is empty, so a split payment makes no sense
        }
        checkout.setPaymentStrategy(payment);
        PaymentResult result = checkout.checkout(*order);
        if (result.isSuccess()) {
            Order& placed = manager_.placeOrder(std::move(order));
            cart.clear();
            success("Order #" + std::to_string(placed.getId()) + " placed. " + result.getMessage());
            pause();
            return;
        }
        error("Payment failed: " + result.getMessage() + " Choose another method.");
    }
}

std::shared_ptr<PaymentStrategy> CustomerScreen::createPayment(int choice, double total) {
    switch (choice) {
        case 1:  return std::make_shared<CashOnDelivery>();
        case 2:  return std::make_shared<CardPayment>(readLine("Card number (16 digits, test only)"));
        case 3:  return std::make_shared<WalletPayment>(customer_);
        default: return createSplitPayment(total);
    }
}

// ---------------- Composite: part wallet, part cash or card ----------------

std::shared_ptr<PaymentStrategy> CustomerScreen::createSplitPayment(double total) {
    double usable = roundToCents(std::min(customer_.getWalletBalance(), total));
    if (usable <= 0) {
        error("Your wallet is empty. Top it up first (customer menu, option 7) or choose another method.");
        return nullptr;
    }
    double fromWallet = readDouble("Amount to pay from the wallet (0.01 - " + fixed2(usable) + ")", 0.01, usable);
    auto split = std::make_shared<SplitPayment>();
    split->addPart(std::make_shared<WalletPayment>(customer_), fromWallet);   // a leaf with a fixed share

    double rest = roundToCents(total - fromWallet);
    if (rest <= 0) {
        println("The wallet covers the whole total.");
        return split;
    }
    println("Rest to pay: " + money(rest));
    println("Pay the rest with:  1) Cash on delivery   2) Card");
    if (readInt("Select", 1, 2) == 1) {
        split->setRest(std::make_shared<CashOnDelivery>());                    // a leaf for the rest
    } else {
        split->setRest(std::make_shared<CardPayment>(readLine("Card number (16 digits, test only)")));
    }
    return split;   // CheckoutService treats this composite exactly like a single payment method
}

// ---------------- Wallet top-up (card only) ----------------

void CustomerScreen::topUpWallet() {
    header("TOP UP WALLET");
    println("Balance: " + money(customer_.getWalletBalance()));
    println("Top-ups are paid by card only (simulated: use 4242 4242 4242 4242).");
    double amount = readDouble("Amount to add (" + fixed2(WalletTopUpService::MIN_AMOUNT) + " - "
                               + fixed2(WalletTopUpService::MAX_AMOUNT) + ", 0 = back)",
                               0, WalletTopUpService::MAX_AMOUNT);
    if (amount == 0) return;
    if (amount < WalletTopUpService::MIN_AMOUNT) {
        error("The smallest top-up is " + money(WalletTopUpService::MIN_AMOUNT) + ".");
        return;
    }
    CardPayment card(readLine("Card number (16 digits, test only)"));
    PaymentResult result = WalletTopUpService().topUp(customer_, card, amount);
    if (result.isSuccess()) {
        success(result.getMessage());
    } else {
        error("Top-up failed: " + result.getMessage());
    }
}

// ---------------- Tracking (State + Observer results) ----------------

void CustomerScreen::trackOrders() {
    header("MY ORDERS");
    std::vector<Order*> orders = manager_.getOrdersFor(customer_);
    if (orders.empty()) {
        println("You have no orders yet.");
    }
    for (const Order* order : orders) {
        println(bold(pad("#" + std::to_string(order->getId()), 7) + pad(order->getStatus(), 18))
                + padLeft(money(order->getTotal()), 10) + "  " + order->getPaymentMethod());
        for (const MenuItemPtr& item : order->getItems()) {
            println("     - " + item->getDescription());
        }
    }
    pause();
}

void CustomerScreen::showNotifications() {
    header("NOTIFICATIONS");
    const std::vector<Notification>& inbox = customer_.getInbox();
    if (inbox.empty()) {
        println("No notifications yet.");
    }
    for (const Notification& n : inbox) {
        println(std::string(n.isRead() ? "  " : "* ") + n.getTimeText() + "  " + n.getMessage());
    }
    customer_.markAllRead();
    pause();
}

void CustomerScreen::cancelOrder() {
    std::vector<Order*> active;
    for (Order* order : manager_.getOrdersFor(customer_)) {
        if (!order->isFinished()) active.push_back(order);
    }
    header("CANCEL AN ORDER");
    if (active.empty()) {
        println("You have no active orders.");
        pause();
        return;
    }
    for (const Order* order : active) {
        println(pad("#" + std::to_string(order->getId()), 7) + order->getStatus());
    }
    int id = readInt("Order id (0 = back)", 0, INT_MAX);
    if (id == 0) return;
    Order* order = manager_.findById(id);
    if (!order || &order->getCustomer() != &customer_) {
        error("You have no order #" + std::to_string(id) + ".");
        return;
    }
    try {
        order->cancel();                     // the current state decides if this is allowed
        success("Order #" + std::to_string(id) + " cancelled.");
    } catch (const IllegalTransition& e) {
        error(e.what());
    }
}

/**
 * Prints numbered items with their prices lined up. The text column grows when an item has a
 * long description (many add-ons). Returns its width so Subtotal/TOTAL can line up too.
 */
int CustomerScreen::printItems(const std::vector<MenuItemPtr>& items) {
    std::vector<std::string> labels;
    for (std::size_t i = 0; i < items.size(); i++) {
        labels.push_back(std::to_string(i + 1) + ". " + items[i]->getDescription());
    }
    int width = std::max(44, columnWidth("", labels, [](const std::string& label) { return label; }));
    for (std::size_t i = 0; i < items.size(); i++) {
        println(pad(labels[i], width) + padLeft(money(items[i]->getPrice()), 10));
    }
    return width;
}

}  // namespace console
}  // namespace quickbite
