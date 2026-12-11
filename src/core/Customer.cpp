#include "core/Customer.h"

#include <stdexcept>

#include "util/Format.h"

namespace quickbite {

Customer::Customer(const std::string& name, const std::string& address, double distanceKm, double walletBalance)
    : name_(trimmed(name)), address_(trimmed(address)), distanceKm_(distanceKm), walletBalance_(walletBalance) {
    if (name_.empty()) {
        throw std::invalid_argument("Name is required.");
    }
    if (address_.empty()) {
        throw std::invalid_argument("Address is required.");
    }
    if (!(distanceKm > 0)) {
        throw std::invalid_argument("Distance must be more than 0 km.");
    }
    if (!(walletBalance >= 0)) {
        throw std::invalid_argument("Wallet balance cannot be negative.");
    }
}

bool Customer::deductFromWallet(double amount) {
    if (amount > walletBalance_) {
        return false;
    }
    walletBalance_ -= amount;
    return true;
}

void Customer::addToWallet(double amount) {
    if (!(amount > 0)) {
        throw std::invalid_argument("Only a positive amount can be added to the wallet.");
    }
    walletBalance_ += amount;
}

void Customer::addNotification(const std::string& message) {
    inbox_.emplace_back(message);
}

int Customer::getUnreadCount() const {
    int count = 0;
    for (const Notification& n : inbox_) {
        if (!n.isRead()) count++;
    }
    return count;
}

void Customer::markAllRead() {
    for (Notification& n : inbox_) {
        n.markRead();
    }
}

}  // namespace quickbite
