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
 * The window version of QuickBite, drawn with Dear ImGui.
 * It uses the same pattern classes as the console version.
 *
 * The code is split over three files:
 *   GuiApp.cpp          header, tabs, live feed, pop-ups, dialogs and actions
 *   GuiCustomerTab.cpp  the Customer tab
 *   GuiStaffTabs.cpp    the Kitchen, Driver, Admin and "How it works" tabs
 */
class GuiApp {
public:
    /** Loads customers, menu and fee options. */
    GuiApp();

    /** Sets fonts, sizes and colours. Call once before the first frame. */
    static void setUpStyle();

    /** Draws the whole window. Called every frame. */
    void drawFrame();

private:
    // The tabs in the top bar.
    enum Tab { CUSTOMER_TAB, KITCHEN_TAB, DRIVER_TAB, ADMIN_TAB, PATTERNS_TAB };

    // ---- frame (GuiApp.cpp) ----
    void drawHeader();       // Logo, title and dark mode switch
    void drawNavigation();   // Tab buttons
    void drawLiveFeed();     // Live feed panel (Observer)
    void drawToasts();       // Short pop-up messages

    // ---- Customer tab (GuiCustomerTab.cpp) ----
    void drawCustomerTab();
    void drawCustomerBar(Customer& customer);            // Greeting and customer picker
    void drawMenuSection();                              // Menu cards by category
    void drawOrdersSection(Customer& customer);          // The customer's orders
    void drawNotificationsSection(Customer& customer);   // The customer's messages
    void drawCartPanel(Customer& customer);              // Right side: cart and checkout
    void drawCartSection(Customer& customer);
    void drawCheckoutSection(Customer& customer);        // Fee and payment choices
    void drawCheckoutSummary(Customer& customer);        // Totals and the order button

    // ---- staff tabs (GuiStaffTabs.cpp) ----
    void drawKitchenTab();
    void drawDriverTab();
    void drawAdminTab();
    void drawPatternsTab();
    void drawTicket(Order& order, bool kitchen, float width);   // One order card

    // ---- dialogs (GuiApp.cpp) ----
    void drawCustomizePopup();     // Add toppings (Decorator)
    void drawNewCustomerPopup();
    void drawTopUpPopup();         // Add money to the wallet

    // ---- actions (GuiApp.cpp) ----
    void startCustomizing(const MenuFactory& factory, const std::string& code);   // Opens the toppings dialog
    void rebuildCustomized();                                                      // Re-wraps the dish in its toppings
    void placeOrder(Customer& customer);
    PaymentStrategy* createPayment(Customer& customer, double total);              // Strategy: pick how to pay
    bool createCustomer();
    bool topUpWallet(Customer& customer);
    void advanceOrder(Order& order);                                               // Moves the order to its next state
    void cancelOrder(Order& order);
    Customer* findCustomer(const std::string& name) const;
    std::string dishCode(const MenuItem* item) const;                              // Menu code of a dish, for its picture
    /** Shows a short pop-up message in the bottom-right corner. */
    void notify(bool ok, const std::string& message);

    OrderManager* manager_;                           // Singleton that holds all orders
    std::vector<Customer*> customers_;
    std::vector<MenuFactory*> menu_;                  // One factory per category
    GuiLiveFeed liveFeed_;                            // Observer for the live feed
    std::vector<DeliveryFeeStrategy*> feeOptions_;    // Delivery fee choices (Strategy)
    std::map<std::string, std::string> dishCodes_;   // dish name -> menu code, to pick its picture

    int activeTab_ = CUSTOMER_TAB;
    std::size_t activeCategory_ = 0;
    bool darkMode_ = false;
    std::size_t selectedCustomer_ = 0;

    // Customize dialog (Decorator): the dish wrapped in the chosen toppings.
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
        bool ok;           // green if true, red if false
        std::string text;
        double shownAt;    // time it appeared, to fade it out
    };
    std::vector<Toast> toasts_;
};

}  // namespace gui
}  // namespace quickbite
