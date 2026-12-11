#include "console/ConsoleApp.h"

#include <cctype>

#include "console/ConsoleScreens.h"
#include "console/ConsoleUtils.h"
#include "console/LiveFeedObserver.h"
#include "core/OrderManager.h"
#include "core/SeedData.h"
#include "menu/factory/CategoryFactories.h"
#include "payment/WalletTopUpService.h"
#include "util/Format.h"

namespace quickbite {
namespace console {

ConsoleApp::ConsoleApp() {
    menu_.push_back(std::make_unique<MainCourseFactory>());
    menu_.push_back(std::make_unique<SideFactory>());
    menu_.push_back(std::make_unique<DrinkFactory>());
    menu_.push_back(std::make_unique<DessertFactory>());
}

void ConsoleApp::run() {
    SeedData::load(customers_);
    OrderManager::getInstance().addGlobalObserver(std::make_shared<LiveFeedObserver>());

    while (true) {
        banner();
        println("1) Customer");
        println("2) Kitchen");
        println("3) Driver");
        println("4) Admin / Reports");
        println("0) Exit");
        line();
        switch (readInt("Select", 0, 4)) {
            case 1: {
                Customer* customer = chooseCustomer();
                if (customer) CustomerScreen(*customer, menu_).show();
                break;
            }
            case 2: KitchenScreen().show(); break;
            case 3: DriverScreen().show(); break;
            case 4: AdminScreen().show(); break;
            default:
                println("Goodbye!");
                return;
        }
    }
}

Customer* ConsoleApp::chooseCustomer() {
    header("WHO ARE YOU?");
    int newCustomerOption = static_cast<int>(customers_.size()) + 1;
    int numberWidth = textWidth(std::to_string(newCustomerOption) + ") ");   // "9) " vs "10) " stays aligned
    auto nameOf = [](const std::unique_ptr<Customer>& c) { return c->getName(); };
    auto addressOf = [](const std::unique_ptr<Customer>& c) { return c->getAddress(); };
    int nameWidth = columnWidth("", customers_, nameOf);
    int addressWidth = columnWidth("", customers_, addressOf);
    for (std::size_t i = 0; i < customers_.size(); i++) {
        const Customer& c = *customers_[i];
        println(pad(std::to_string(i + 1) + ")", numberWidth) + pad(c.getName(), nameWidth)
                + pad(c.getAddress(), addressWidth) + "wallet " + money(c.getWalletBalance()));
    }
    println(pad(std::to_string(newCustomerOption) + ")", numberWidth) + "+ New customer");
    println("0) Back");
    int choice = readInt("Select", 0, newCustomerOption);
    if (choice == 0) return nullptr;
    if (choice == newCustomerOption) return createCustomer();
    return customers_[static_cast<std::size_t>(choice - 1)].get();
}

Customer* ConsoleApp::createCustomer() {
    header("NEW CUSTOMER");
    println("Enter 0 as the name to cancel.");
    std::string name;
    while (true) {
        name = readText("Name", 20);
        if (name == "0") return nullptr;
        if (!findCustomer(name)) break;
        error("A customer called " + name + " already exists. Please pick another name.");
    }
    std::string address = readText("Delivery address", 30);
    double distanceKm = readDouble("Distance from the restaurant in km", 0.1, 50);
    auto customer = std::make_unique<Customer>(name, address, distanceKm, 0.0);

    // Wallets only get money from a card, so a new wallet starts at 0 with an optional top-up.
    println("Your wallet starts at 0.00. You can top it up now by card (simulated: 4242 4242 4242 4242).");
    while (true) {
        double amount = readDouble("Top-up amount (" + fixed2(WalletTopUpService::MIN_AMOUNT) + " - "
                                   + fixed2(WalletTopUpService::MAX_AMOUNT) + ", 0 to skip)",
                                   0, WalletTopUpService::MAX_AMOUNT);
        if (amount == 0) break;
        if (amount < WalletTopUpService::MIN_AMOUNT) {
            error("The smallest top-up is " + money(WalletTopUpService::MIN_AMOUNT) + ".");
            continue;
        }
        CardPayment card(readLine("Card number (16 digits, test only)"));
        PaymentResult result = WalletTopUpService().topUp(*customer, card, amount);
        if (result.isSuccess()) {
            success(result.getMessage());
            break;
        }
        error("Top-up failed: " + result.getMessage() + " Try again, or enter 0 to skip.");
    }

    customers_.push_back(std::move(customer));
    Customer* created = customers_.back().get();
    success("Welcome, " + created->getName() + "! Your account is ready.");
    return created;
}

Customer* ConsoleApp::findCustomer(const std::string& name) const {
    auto lower = [](std::string text) {
        for (char& c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return text;
    };
    std::string wanted = lower(trimmed(name));
    for (const auto& c : customers_) {
        if (lower(c->getName()) == wanted) return c.get();
    }
    return nullptr;
}

}  // namespace console
}  // namespace quickbite
