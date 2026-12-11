#pragma once

#include <memory>
#include <vector>

#include "menu/MenuItem.h"
#include "menu/addons/AddOn.h"
#include "payment/PaymentStrategy.h"

namespace quickbite {

class Customer;
class MenuCategoryFactory;
class Order;
class OrderManager;

namespace console {

/** Customer side: browse (Factory Method), customize (Decorator), checkout (Strategy), track (State/Observer). */
class CustomerScreen {
public:
    CustomerScreen(Customer& customer, const std::vector<std::unique_ptr<MenuCategoryFactory>>& categories);
    void show();

private:
    void browseMenu();
    void browseCategory(const MenuCategoryFactory& factory);
    MenuItemPtr customize(MenuItemPtr item, const std::vector<AddOn>& addOns);
    void viewCart();
    void checkout();
    std::shared_ptr<PaymentStrategy> createPayment(int choice, double total);
    std::shared_ptr<PaymentStrategy> createSplitPayment(double total);
    void trackOrders();
    void showNotifications();
    void cancelOrder();
    void topUpWallet();
    int printItems(const std::vector<MenuItemPtr>& items);

    Customer& customer_;
    const std::vector<std::unique_ptr<MenuCategoryFactory>>& categories_;
    OrderManager& manager_;
};

/** Kitchen side: shows the queue kept by the KitchenDisplay observer and moves orders forward. */
class KitchenScreen {
public:
    KitchenScreen();
    void show();

private:
    void advance(const std::vector<Order*>& queue);
    void cancel();

    OrderManager& manager_;
};

/** Driver side: shows the pickup list kept by the DriverDispatcher observer. */
class DriverScreen {
public:
    DriverScreen();
    void show();

private:
    OrderManager& manager_;
};

/** Admin side: numbers collected by the SalesReport observer plus every order in the system. */
class AdminScreen {
public:
    AdminScreen();
    void show();

private:
    OrderManager& manager_;
};

}  // namespace console
}  // namespace quickbite
