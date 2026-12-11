#pragma once

#include <string>

#include "delivery/DeliveryFeeStrategy.h"

namespace quickbite {

/** Strategy pattern - CONCRETE STRATEGY: same fee for every order. */
class FlatFee : public DeliveryFeeStrategy {
public:
    explicit FlatFee(double fee) : fee_(fee) {}
    double calculateFee(const Order& order) const override;
    std::string getDescription() const override;

private:
    double fee_;
};

/** Strategy pattern - CONCRETE STRATEGY: price per km to the customer's address, with a minimum. */
class DistanceBasedFee : public DeliveryFeeStrategy {
public:
    DistanceBasedFee(double pricePerKm, double minimumFee) : pricePerKm_(pricePerKm), minimumFee_(minimumFee) {}
    double calculateFee(const Order& order) const override;
    std::string getDescription() const override;

private:
    double pricePerKm_;
    double minimumFee_;
};

/** Strategy pattern - CONCRETE STRATEGY: free delivery when the subtotal reaches a threshold. */
class FreeAboveThreshold : public DeliveryFeeStrategy {
public:
    FreeAboveThreshold(double threshold, double feeBelowThreshold)
        : threshold_(threshold), feeBelowThreshold_(feeBelowThreshold) {}
    double calculateFee(const Order& order) const override;
    std::string getDescription() const override;

private:
    double threshold_;
    double feeBelowThreshold_;
};

}  // namespace quickbite
