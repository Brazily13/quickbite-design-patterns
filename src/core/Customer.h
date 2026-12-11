#pragma once

#include <string>
#include <vector>

#include "core/Notification.h"
#include "order/Cart.h"

namespace quickbite {

/** A customer: delivery address, wallet, shopping cart and notification inbox. */
class Customer {
public:
    /** Throws std::invalid_argument if a detail is missing or out of range. */
    Customer(const std::string& name, const std::string& address, double distanceKm, double walletBalance);

    // Orders and payments point at their customer, so a customer must never be copied.
    Customer(const Customer&) = delete;
    Customer& operator=(const Customer&) = delete;

    const std::string& getName() const    { return name_; }
    const std::string& getAddress() const { return address_; }
    double getDistanceKm() const          { return distanceKm_; }
    double getWalletBalance() const       { return walletBalance_; }
    Cart& getCart()                       { return cart_; }
    const Cart& getCart() const           { return cart_; }

    /** Returns false (and changes nothing) if the balance is too low. */
    bool deductFromWallet(double amount);

    /** Adds money (a card top-up or a refund). Throws std::invalid_argument if amount <= 0. */
    void addToWallet(double amount);

    void addNotification(const std::string& message);
    const std::vector<Notification>& getInbox() const { return inbox_; }
    int getUnreadCount() const;
    void markAllRead();

private:
    std::string name_;
    std::string address_;
    double distanceKm_;
    double walletBalance_;
    Cart cart_;
    std::vector<Notification> inbox_;
};

}  // namespace quickbite
