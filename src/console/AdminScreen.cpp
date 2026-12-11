#include "console/ConsoleScreens.h"
#include "console/ConsoleUtils.h"
#include "core/Customer.h"
#include "core/OrderManager.h"

namespace quickbite {
namespace console {

AdminScreen::AdminScreen() : manager_(OrderManager::getInstance()) {}

void AdminScreen::show() {
    const SalesReport& report = manager_.getSalesReport();
    header("ADMIN REPORT");
    println("Orders: " + std::to_string(manager_.getAllOrders().size())
            + "   Delivered: " + std::to_string(report.getDeliveredCount())
            + "   Cancelled: " + std::to_string(report.getCancelledCount())
            + "   Active: " + std::to_string(manager_.countActive()));
    println(bold("Revenue (delivered): " + money(report.getRevenue())));
    std::string byPayment = "By payment: ";
    if (report.getRevenueByPayment().empty()) {
        byPayment += "-";
    }
    for (const auto& entry : report.getRevenueByPayment()) {
        byPayment += entry.first + " " + money(entry.second) + "  ";
    }
    println(byPayment);

    header("ALL ORDERS");
    std::vector<Order*> orders = manager_.getAllOrders();
    int idWidth = columnWidth("ID", orders, [](const Order* o) { return "#" + std::to_string(o->getId()); });
    int nameWidth = columnWidth("CUSTOMER", orders, [](const Order* o) { return o->getCustomer().getName(); });
    int statusWidth = columnWidth("STATUS", orders, [](const Order* o) { return o->getStatus(); });
    int totalWidth = columnWidth("TOTAL", orders, [](const Order* o) { return money(o->getTotal()); });  // right-aligned
    println(pad("ID", idWidth) + pad("CUSTOMER", nameWidth) + pad("STATUS", statusWidth)
            + padLeft("TOTAL", totalWidth) + "  PAYMENT");
    for (const Order* order : orders) {
        println(pad("#" + std::to_string(order->getId()), idWidth) + pad(order->getCustomer().getName(), nameWidth)
                + pad(order->getStatus(), statusWidth) + padLeft(money(order->getTotal()), totalWidth)
                + "  " + order->getPaymentMethod());
    }
    pause();
}

}  // namespace console
}  // namespace quickbite
