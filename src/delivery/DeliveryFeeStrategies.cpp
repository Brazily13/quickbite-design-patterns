#include "delivery/DeliveryFeeStrategies.h"

#include <algorithm>

#include "core/Customer.h"
#include "order/Order.h"
#include "util/Format.h"

namespace quickbite {

// ---------------- FlatFee ----------------

double FlatFee::calculateFee(const Order&) const {
    return fee_;
}

std::string FlatFee::getDescription() const {
    return "Flat fee " + fixed2(fee_);
}

// ---------------- DistanceBasedFee ----------------

double DistanceBasedFee::calculateFee(const Order& order) const {
    return std::max(minimumFee_, order.getCustomer().getDistanceKm() * pricePerKm_);
}

std::string DistanceBasedFee::getDescription() const {
    return "By distance " + fixed2(pricePerKm_) + "/km (min " + fixed2(minimumFee_) + ")";
}

// ---------------- FreeAboveThreshold ----------------

double FreeAboveThreshold::calculateFee(const Order& order) const {
    return order.getSubtotal() >= threshold_ ? 0.0 : feeBelowThreshold_;
}

std::string FreeAboveThreshold::getDescription() const {
    return "Free over " + fixed2(threshold_) + " (else " + fixed2(feeBelowThreshold_) + ")";
}

}  // namespace quickbite
