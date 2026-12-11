#include <algorithm>
#include <climits>

#include "console/ConsoleScreens.h"
#include "console/ConsoleUtils.h"
#include "core/Customer.h"
#include "core/OrderManager.h"

namespace quickbite {
namespace console {

KitchenScreen::KitchenScreen() : manager_(OrderManager::getInstance()) {}

void KitchenScreen::show() {
    while (true) {
        header("KITCHEN QUEUE");
        std::vector<Order*> queue = manager_.getKitchenDisplay().getQueue();
        if (queue.empty()) {
            println("(no orders in the queue)");
        } else {
            int idWidth = columnWidth("ID", queue, [](const Order* o) { return "#" + std::to_string(o->getId()); });
            int nameWidth = columnWidth("CUSTOMER", queue, [](const Order* o) { return o->getCustomer().getName(); });
            println(pad("ID", idWidth) + pad("CUSTOMER", nameWidth) + "STATUS");
            for (const Order* order : queue) {
                println(bold(pad("#" + std::to_string(order->getId()), idWidth)
                             + pad(order->getCustomer().getName(), nameWidth) + order->getStatus()));
                for (const MenuItemPtr& item : order->getItems()) {
                    println("     - " + item->getDescription());
                }
            }
        }
        line();
        println("1) Advance order (start preparing / mark ready)");
        println("2) Cancel order");
        println("0) Back");
        int choice = readInt("Select", 0, 2);
        if (choice == 0) return;
        if (choice == 1) advance(queue);
        else cancel();
    }
}

void KitchenScreen::advance(const std::vector<Order*>& queue) {
    Order* order = manager_.findById(readInt("Order id", 0, INT_MAX));
    if (!order || std::find(queue.begin(), queue.end(), order) == queue.end()) {
        error("That order is not in the kitchen queue.");
        return;
    }
    std::string before = order->getStatus();
    order->next();                           // PLACED -> PREPARING or PREPARING -> READY_FOR_PICKUP
    success("#" + std::to_string(order->getId()) + ": " + before + " -> " + order->getStatus());
}

void KitchenScreen::cancel() {
    int id = readInt("Order id", 0, INT_MAX);
    Order* order = manager_.findById(id);
    if (!order) {
        error("No order #" + std::to_string(id) + ".");
        return;
    }
    try {
        order->cancel();
        success("Order #" + std::to_string(id) + " cancelled.");
    } catch (const IllegalTransition& e) {
        error(e.what());                     // the State pattern refused the action
    }
}

}  // namespace console
}  // namespace quickbite
