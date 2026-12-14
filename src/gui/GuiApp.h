#pragma once

#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "gui/GuiLiveFeed.h"
#include "patterns/Customer.h"
#include "patterns/FactoryMethod.h"
#include "patterns/Order.h"
#include "patterns/Singleton.h"
#include "patterns/Strategy.h"

namespace quickbite {
namespace gui {

/**
 * The window version of QuickBite, drawn with Dear ImGui one frame at a time.
 * Like the console version it only uses the pattern classes in src/patterns/, so both front ends
 * share the same pattern code.
 *
 * The drawing code is split over three files:
 *   GuiApp.cpp          header bar, navigation, live feed, pop-up messages, dialogs and actions
 *   GuiCustomerTab.cpp  the Customer tab (menu, cart, checkout, orders, notifications)
 *   GuiStaffTabs.cpp    the Kitchen, Driver, Admin and "How it works" tabs
 */
class GuiApp {
public:
    GuiApp();

    /** Fonts, sizes and colours. Call once before the first frame. */
    static void setUpStyle();

    /** Draws the whole window. Called once per frame by main.cpp. */
    void drawFrame();

private:
    enum Tab { CUSTOMER_TAB, KITCHEN_TAB, DRIVER_TAB, ADMIN_TAB, PATTERNS_TAB };

    // ---- frame (GuiApp.cpp) ----
    void drawHeader();
    void drawNavigation();
    void drawLiveFeed();
    void drawToasts();

    // ---- Customer tab (GuiCustomerTab.cpp) ----
    void drawCustomerTab();
    void drawCustomerBar(Customer& customer);
    void drawMenuSection();
    void drawOrdersSection(Customer& customer);
    void drawNotificationsSection(Customer& customer);
    void drawCartPanel(Customer& customer);
    void drawCartSection(Customer& customer);
    void drawCheckoutSection(Customer& customer);
    void drawCheckoutSummary(Customer& customer);

    // ---- staff tabs (GuiStaffTabs.cpp) ----
    void drawKitchenTab();
    void drawDriverTab();
    void drawAdminTab();
    void drawPatternsTab();
    void drawTicket(Order& order, bool kitchen, float width);

    // ---- dialogs (GuiApp.cpp) ----
    void drawCustomizePopup();
    void drawNewCustomerPopup();
    void drawTopUpPopup();

    // ---- actions (GuiApp.cpp) ----
    void startCustomizing(const MenuFactory& factory, const std::string& code);
    void rebuildCustomized();
    void placeOrder(Customer& customer);
    PaymentStrategy* createPayment(Customer& customer, double total);
    bool createCustomer();
    bool topUpWallet(Customer& customer);
    void advanceOrder(Order& order);
    void cancelOrder(Order& order);
    Customer* findCustomer(const std::string& name) const;
    std::string dishCode(const MenuItem* item) const;
    /** Shows a short pop-up message in the bottom-right corner. */
    void notify(bool ok, const std::string& message);

    OrderManager* manager_;
    std::vector<Customer*> customers_;
    std::vector<MenuFactory*> menu_;
    GuiLiveFeed liveFeed_;
    std::vector<DeliveryFeeStrategy*> feeOptions_;
    std::map<std::string, std::string> dishCodes_;   // dish name -> menu code, to pick its picture

    int activeTab_ = CUSTOMER_TAB;
    std::size_t activeCategory_ = 0;
    bool darkMode_ = false;
    std::size_t selectedCustomer_ = 0;

    // Customize dialog (Decorator): the dish from the factory, wrapped in the toppings chosen so far.
    bool openCustomize_ = false;
    const MenuFactory* customizeFactory_ = nullptr;
    std::string customizeCode_;
    MenuItem* customized_ = nullptr;
    std::vector<std::string> appliedToppings_;

    // Checkout (Strategy, and Composite for a split payment)
    int feeChoice_ = 0;
    int paymentChoice_ = 0;      // 0 = cash, 1 = card, 2 = wallet, 3 = part wallet + the rest by cash/card
    char cardNumber_[64] = "";
    double walletShare_ = 0.0;   // split payment: the amount taken from the wallet
    int restChoice_ = 0;         // split payment: 0 = rest in cash, 1 = rest by card
    bool cardFieldShown_ = false;

    // Top-up dialog (card only)
    bool openTopUp_ = false;
    double topUpAmount_ = 100.0;
    char topUpCard_[64] = "";
    std::string topUpError_;

    // New customer dialog
    bool openNewCustomer_ = false;
    char newName_[128] = "";
    char newAddress_[128] = "";
    double newDistanceKm_ = 1.0;
    double newTopUp_ = 0.0;      // optional first top-up, paid by card
    char newCard_[64] = "";
    std::string formError_;

    // Pop-up messages
    struct Toast {
        bool ok;
        std::string text;
        double shownAt;
    };
    std::vector<Toast> toasts_;
};

}  // namespace gui
}  // namespace quickbite
