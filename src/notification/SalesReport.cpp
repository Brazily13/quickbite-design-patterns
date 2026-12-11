#include "notification/SalesReport.h"

#include "order/Order.h"
#include "order/state/OrderStates.h"

namespace quickbite {

void SalesReport::update(Order& order) {
    if (order.isIn<DeliveredState>()) {
        deliveredCount_++;
        revenue_ += order.getTotal();
        for (auto& entry : revenueByPayment_) {
            if (entry.first == order.getPaymentMethod()) {
                entry.second += order.getTotal();
                return;
            }
        }
        revenueByPayment_.emplace_back(order.getPaymentMethod(), order.getTotal());
    } else if (order.isIn<CancelledState>()) {
        cancelledCount_++;
    }
}

}  // namespace quickbite
