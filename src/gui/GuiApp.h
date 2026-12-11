#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "core/Customer.h"
#include "delivery/DeliveryFeeStrategy.h"
#include "gui/GuiLiveFeed.h"
#include "menu/factory/MenuCategoryFactory.h"
#include "payment/PaymentStrategy.h"

namespace quickbite {

class Order;
class OrderManager;

namespace gui {

/**
 * The window version of QuickBite, drawn with Dear ImGui (one frame at a time).
 * Like the console screens it only uses the pattern classes' public methods, so the core library
 * is shared unchanged by both front ends.
 */
class GuiApp {
public:
    GuiApp();

    /** Colours, rounding and spacing. Call once before the first frame. */
    static void applyStyle();

    /** Draws the whole window. Called once per frame by main.cpp. */
    void drawFrame();

private:
    // ---- layout ----
    void drawTopBar();
    void drawLiveFeed();
    void drawStatusBar();

    // ---- Customer tab ----
    void drawCustomerTab();
    void drawMenuSection();
    void drawOrdersSection(Customer& customer);
    void drawCartSection(Customer& customer);
    void drawCheckoutSection(Customer& customer);
    void drawCheckoutSummary(Customer& customer);
    void drawNotificationsSection(Customer& customer);

    // ---- other tabs ----
    void drawKitchenTab();
    void drawDriverTab();
    void drawAdminTab();
    void drawPatternsTab();

    // ---- popups ----
    void drawCustomizePopup();
    void drawNewCustomerPopup();
    void drawTopUpPopup();

    // ---- actions ----
    void startCustomizing(const MenuCategoryFactory& factory, const std::string& code);
    void placeOrder(Customer& customer);
    std::shared_ptr<PaymentStrategy> createPayment(Customer& customer, double total);
    bool createCustomer();
    bool topUpWallet(Customer& customer);
    void advanceOrder(Order& order);
    void cancelOrder(Order& order);
    Customer* findCustomer(const std::string& name) const;
    void setMessage(bool ok, const std::string& message);

    OrderManager& manager_;
    std::vector<std::unique_ptr<Customer>> customers_;
    std::vector<std::unique_ptr<MenuCategoryFactory>> menu_;
    std::shared_ptr<GuiLiveFeed> liveFeed_;
    std::vector<std::shared_ptr<DeliveryFeeStrategy>> feeOptions_;

    std::size_t selectedCustomer_ = 0;

    // Customize popup (Decorator): steps_[0] is the plain dish, each later step wraps one more add-on.
    bool openCustomize_ = false;
    const MenuCategoryFactory* customizeFactory_ = nullptr;
    std::vector<MenuItemPtr> customizeSteps_;
    std::vector<AddOn> appliedAddOns_;

    // Checkout (Strategy, and Composite for a split payment)
    int feeChoice_ = 0;
    int paymentChoice_ = 0;   // 0 = cash, 1 = card, 2 = wallet, 3 = part wallet + the rest by cash/card
    char cardNumber_[64] = "";
    double walletShare_ = 0.0;   // split payment: the amount taken from the wallet
    int restChoice_ = 0;         // split payment: 0 = rest in cash, 1 = rest by card
    bool cardFieldShown_ = false;

    // Top-up popup (card only)
    bool openTopUp_ = false;
    double topUpAmount_ = 100.0;
    char topUpCard_[64] = "";
    std::string topUpError_;

    // New customer popup
    bool openNewCustomer_ = false;
    char newName_[128] = "";
    char newAddress_[128] = "";
    double newDistanceKm_ = 1.0;
    double newTopUp_ = 0.0;      // optional first top-up, paid by card
    char newCard_[64] = "";
    std::string formError_;

    // Result of the last action, shown in the status bar
    bool messageOk_ = true;
    std::string message_;
};

}  // namespace gui
}  // namespace quickbite
