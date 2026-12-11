#pragma once

#include <string>

namespace quickbite {

class Order;

/** Strategy pattern - STRATEGY interface for calculating the delivery fee. */
class DeliveryFeeStrategy {
public:
    virtual ~DeliveryFeeStrategy() = default;
    virtual double calculateFee(const Order& order) const = 0;
    virtual std::string getDescription() const = 0;
};

}  // namespace quickbite
