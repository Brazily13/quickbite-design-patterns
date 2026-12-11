#pragma once

#include <string>
#include <utility>
#include <vector>

#include "notification/OrderObserver.h"

namespace quickbite {

/** Observer pattern - CONCRETE OBSERVER: collects revenue and counts for the admin report. */
class SalesReport : public OrderObserver {
public:
    void update(Order& order) override;

    int getDeliveredCount() const { return deliveredCount_; }
    int getCancelledCount() const { return cancelledCount_; }
    double getRevenue() const     { return revenue_; }

    /** (payment method, revenue) in the order each method was first used. */
    const std::vector<std::pair<std::string, double>>& getRevenueByPayment() const {
        return revenueByPayment_;
    }

private:
    int deliveredCount_ = 0;
    int cancelledCount_ = 0;
    double revenue_ = 0;
    std::vector<std::pair<std::string, double>> revenueByPayment_;
};

}  // namespace quickbite
