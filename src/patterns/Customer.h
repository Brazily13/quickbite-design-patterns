#pragma once

#include <string>
#include <vector>
using namespace std;

#include "patterns/MenuItem.h"
#include "util/Format.h"

// One message in a customer's inbox. CustomerNotifier writes these.
class Notification {
public:
    string message;
    string time;        // when it arrived, e.g. "14:05"
    bool read = false;  // true once the customer has seen it
};

// A customer: address, wallet, cart and inbox. Plain data, not a pattern.
class Customer {
private:
    string name;
    string address;
    double distanceKm;           // used to work out the delivery fee
    double walletBalance;        // money in the app wallet
    vector<MenuItem*> cart;      // items not ordered yet
    vector<Notification> inbox;  // order updates

public:
    Customer(string name, string address, double distanceKm, double walletBalance)
        : name(name), address(address), distanceKm(distanceKm), walletBalance(walletBalance) {}

    ~Customer() { clearCart(); }

    // Getters
    string getName() const { return name; }
    string getAddress() const { return address; }
    double getDistanceKm() const { return distanceKm; }

    // ---------------- Wallet ----------------

    double getWalletBalance() const { return walletBalance; }

    // Takes money from the wallet. Returns false if there is not enough.
    bool deductFromWallet(double amount) {
        if (amount > walletBalance) return false;
        walletBalance -= amount;
        return true;
    }

    // Adds money to the wallet.
    void addToWallet(double amount) { walletBalance += amount; }

    // ---------------- Cart ----------------

    const vector<MenuItem*>& getCart() const { return cart; }

    // Adds an item to the cart.
    void addToCart(MenuItem* item) { cart.push_back(item); }

    // Removes and deletes the item at this position.
    void removeFromCart(int index) {
        if (index < 0 || index >= (int)cart.size()) return;
        delete cart[index];
        cart.erase(cart.begin() + index);
    }

    // Removes and deletes every item.
    void clearCart() {
        for (MenuItem* item : cart) delete item;
        cart.clear();
    }

    // Empties the cart without deleting items, since the order now owns them.
    void emptyCartAfterOrder() { cart.clear(); }

    // Adds up the cart prices.
    double getCartSubtotal() const {
        double sum = 0;
        for (MenuItem* item : cart) sum += item->getPrice();
        return sum;
    }

    // ---------------- Inbox ----------------

    // Adds a message with the current time.
    void addNotification(string message) {
        Notification n;
        n.message = message;
        n.time = clockTime("%H:%M");
        inbox.push_back(n);
    }

    const vector<Notification>& getInbox() const { return inbox; }

    // Counts messages not read yet.
    int getUnreadCount() const {
        int count = 0;
        for (const Notification& n : inbox) {
            if (!n.read) count++;
        }
        return count;
    }

    // Marks every message as read.
    void markAllRead() {
        for (Notification& n : inbox) n.read = true;
    }
};
