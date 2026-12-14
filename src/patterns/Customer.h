#pragma once

#include <string>
#include <vector>
using namespace std;

#include "patterns/MenuItem.h"
#include "util/Format.h"

// One message in a customer's inbox (written by the CustomerNotifier observer).
class Notification {
public:
    string message;
    string time;        // "14:05", when it arrived
    bool read = false;
};

// A customer: address, wallet, cart and inbox. (Not a pattern, just the data the patterns use.)
class Customer {
private:
    string name;
    string address;
    double distanceKm;
    double walletBalance;
    vector<MenuItem*> cart;
    vector<Notification> inbox;

public:
    Customer(string name, string address, double distanceKm, double walletBalance)
        : name(name), address(address), distanceKm(distanceKm), walletBalance(walletBalance) {}

    ~Customer() { clearCart(); }

    string getName() const { return name; }
    string getAddress() const { return address; }
    double getDistanceKm() const { return distanceKm; }

    // ---------------- Wallet ----------------

    double getWalletBalance() const { return walletBalance; }

    // Returns false (and takes nothing) if the balance is too low.
    bool deductFromWallet(double amount) {
        if (amount > walletBalance) return false;
        walletBalance -= amount;
        return true;
    }

    void addToWallet(double amount) { walletBalance += amount; }

    // ---------------- Cart ----------------

    const vector<MenuItem*>& getCart() const { return cart; }

    void addToCart(MenuItem* item) { cart.push_back(item); }

    void removeFromCart(int index) {
        if (index < 0 || index >= (int)cart.size()) return;
        delete cart[index];
        cart.erase(cart.begin() + index);
    }

    void clearCart() {
        for (MenuItem* item : cart) delete item;
        cart.clear();
    }

    // After a successful checkout the items belong to the order: empty the cart without deleting them.
    void emptyCartAfterOrder() { cart.clear(); }

    double getCartSubtotal() const {
        double sum = 0;
        for (MenuItem* item : cart) sum += item->getPrice();
        return sum;
    }

    // ---------------- Inbox ----------------

    void addNotification(string message) {
        Notification n;
        n.message = message;
        n.time = clockTime("%H:%M");
        inbox.push_back(n);
    }

    const vector<Notification>& getInbox() const { return inbox; }

    int getUnreadCount() const {
        int count = 0;
        for (const Notification& n : inbox) {
            if (!n.read) count++;
        }
        return count;
    }

    void markAllRead() {
        for (Notification& n : inbox) n.read = true;
    }
};
