#include <algorithm>
#include <climits>

#include "console/ConsoleScreens.h"
#include "console/ConsoleUtils.h"
#include "core/Customer.h"
#include "core/OrderManager.h"

namespace quickbite {
namespace console {

DriverScreen::DriverScreen() : manager_(OrderManager::getInstance()) {}

void DriverScreen::show() {
    while (true) {
        header("DRIVER: PICKUPS");
        std::vector<Order*> pickups = manager_.getDriverDispatcher().getPickups();
        if (pickups.empty()) {
            println("(nothing to deliver right now)");
        }
        int idWidth = columnWidth("ID", pickups, [](const Order* o) { return "#" + std::to_string(o->getId()); });
        int nameWidth = columnWidth("CUSTOMER", pickups, [](const Order* o) { return o->getCustomer().getName(); });
        if (!pickups.empty()) {
            println(pad("ID", idWidth) + pad("CUSTOMER", nameWidth) + "STATUS");
        }
        for (const Order* order : pickups) {
            const Customer& customer = order->getCustomer();
            println(bold(pad("#" + std::to_string(order->getId()), idWidth) + pad(customer.getName(), nameWidth)
                         + order->getStatus()));
            println("     " + customer.getAddress() + " (" + decimal(customer.getDistanceKm()) + " km)  -  "
                    + money(order->getTotal()) + "  " + order->getPaymentMethod());
        }
        line();
        println("1) Advance order (pick up / mark delivered)");
        println("0) Back");
        if (readInt("Select", 0, 1) == 0) return;

        Order* order = manager_.findById(readInt("Order id", 0, INT_MAX));
        if (!order || std::find(pickups.begin(), pickups.end(), order) == pickups.end()) {
            error("That order is not on the pickup list.");
            continue;
        }
        std::string before = order->getStatus();
        order->next();                       // READY_FOR_PICKUP -> OUT_FOR_DELIVERY -> DELIVERED
        success("#" + std::to_string(order->getId()) + ": " + before + " -> " + order->getStatus());
    }
}

}  // namespace console
}  // namespace quickbite
