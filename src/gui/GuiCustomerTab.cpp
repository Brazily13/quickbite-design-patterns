// The Customer tab: greeting, menu, orders, notifications, cart and checkout.

#define IMGUI_DEFINE_MATH_OPERATORS
#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <string>

#include "imgui.h"

#include "gui/DishArt.h"
#include "gui/GuiApp.h"
#include "gui/Theme.h"
#include "gui/Widgets.h"
#include "util/Format.h"

namespace quickbite {
namespace gui {

using ui::Icon;

namespace {

// Small helpers used only in this file.
const ImVec4 WHITE(1, 1, 1, 1);

std::string kmText(double km) {   // distance as short text: 4 -> "4.0", 0.15 -> "0.15"
    char buffer[32];
    std::snprintf(buffer, sizeof buffer, "%.2f", km);
    std::string value = buffer;
    while (value.size() > 1 && value.back() == '0' && value[value.size() - 2] != '.') value.pop_back();
    return value;
}

/** A category button with a small dish picture. Returns true when clicked. */
bool categoryChip(const std::string& label, bool selected, const std::string& sampleCode) {
    const Palette& p = Theme::colors();
    ui::pushSemibold(0.95f);
    ImVec2 ts = ImGui::CalcTextSize(label.c_str());
    float h = 46.0f;
    float w = ts.x + 66.0f;
    ImVec2 a = ImGui::GetCursorScreenPos();
    bool pressed = ImGui::InvisibleButton((label + "##category").c_str(), ImVec2(w, h));
    bool hovered = ImGui::IsItemHovered();
    if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);

    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 b(a.x + w, a.y + h);
    float r = h * 0.5f;
    ImVec4 fg = p.text;
    if (selected) {
        dl->AddRectFilled(ImVec2(a.x + 4, a.y + 5), ImVec2(b.x - 4, b.y + 5), ui::u32(p.primary, 0.25f), r);
        ui::gradientRect(dl, a, b, p.primary, p.accent, r);
        fg = WHITE;
    } else {
        dl->AddRectFilled(a, b, ui::u32(hovered ? ui::mix(p.surface, p.primary, 0.08f) : p.surface), r);
        dl->AddRect(a, b, ui::u32(hovered ? ui::withAlpha(p.primary, 0.6f) : p.border), r, 0, 1.5f);
    }
    // Dish picture and label
    ImVec2 art(a.x + 24.0f, a.y + h * 0.5f);
    dl->AddCircleFilled(art, 17.0f, selected ? ui::u32(WHITE, 0.92f) : ImGui::GetColorU32(DishArt::tint(sampleCode)));
    DishArt::draw(dl, art, 26.0f, sampleCode);
    dl->AddText(ImVec2(a.x + 48.0f, a.y + (h - ts.y) * 0.5f), ui::u32(fg), label.c_str());
    ui::popFont();
    return pressed;
}

}  // namespace

// Draws the Customer tab in two columns.
void GuiApp::drawCustomerTab() {
    Customer& customer = *customers_[selectedCustomer_];
    ImVec2 available = ImGui::GetContentRegionAvail();
    float rightWidth = std::max(390.0f, available.x * 0.41f);
    float leftWidth = available.x - rightWidth - ImGui::GetStyle().ItemSpacing.x;

    // Left column: customer bar on top, then a scrolling menu, orders and notifications
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(4, 4));
    ImGui::BeginChild("customerColumn", ImVec2(leftWidth, available.y), ImGuiChildFlags_AlwaysUseWindowPadding,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    drawCustomerBar(customer);
    ImGui::BeginChild("customerLeft", ImVec2(0, 0), ImGuiChildFlags_AlwaysUseWindowPadding);
    ImGui::PopStyleVar();
    drawMenuSection();
    ImGui::Dummy(ImVec2(0, 8));
    drawOrdersSection(customer);
    ImGui::Dummy(ImVec2(0, 8));
    drawNotificationsSection(customer);
    ImGui::Dummy(ImVec2(0, 8));
    ImGui::EndChild();
    ImGui::EndChild();

    // Right column: cart and checkout
    ImGui::SameLine();
    drawCartPanel(customer);
}

// Draws the card with the greeting, customer picker, new customer button and wallet.
void GuiApp::drawCustomerBar(Customer& customer) {
    const Palette& p = Theme::colors();
    ui::beginCard(0.0f, 14.0f);
    float startX = ImGui::GetCursorPosX();
    float startScreenX = ImGui::GetCursorScreenPos().x;
    float innerWidth = ui::cardInnerWidth();

    // Row 1: avatar and greeting
    float rowTop = ImGui::GetCursorPosY();
    const float rowHeight = 52.0f;
    std::string firstName = customer.getName().substr(0, customer.getName().find(' '));
    ui::avatar(customer.getName(), 26.0f);
    ImGui::SameLine(0.0f, 12.0f);
    ImGui::SetCursorPosY(rowTop);
    ImGui::BeginGroup();
    ui::title("Hi, " + firstName + "!", 1.25f);
    ui::icon(Icon::Pin, 16.0f, p.textMuted);
    ImGui::SameLine(0.0f, 4.0f);
    ui::textMuted(customer.getAddress() + "  \xC2\xB7  " + kmText(customer.getDistanceKm()) + " km away");
    ImGui::EndGroup();
    float greetingRight = ImGui::GetItemRectMax().x - startScreenX;   // where the greeting ends

    // Customer picker and "New customer" button: beside the greeting if they fit
    const float preferredComboWidth = 170.0f;
    const float minComboWidth = 110.0f;
    const float gap = 16.0f;
    float spacing = ImGui::GetStyle().ItemSpacing.x;
    ui::pushSemibold(0.95f);
    float newWidth = ImGui::CalcTextSize("+ New customer").x + 28.0f;
    ui::popFont();

    bool fitsBeside = greetingRight + gap + preferredComboWidth + spacing + newWidth <= innerWidth;
    float comboWidth = preferredComboWidth;
    float controlsTop = rowTop;
    if (fitsBeside) {
        ui::sameLineAt(startX + innerWidth - comboWidth - newWidth - spacing);
    } else {
        // Too narrow: put them on their own row
        comboWidth = std::max(minComboWidth, innerWidth - newWidth - spacing);
        controlsTop = rowTop + rowHeight + 4.0f;
        ImGui::SetCursorPos(ImVec2(startX, controlsTop));
    }
    ImGui::SetCursorPosY(controlsTop + (rowHeight - ImGui::GetFrameHeight()) * 0.5f);
    ImGui::SetNextItemWidth(comboWidth);
    // Customer picker
    if (ImGui::BeginCombo("##customer", customer.getName().c_str())) {
        for (std::size_t i = 0; i < customers_.size(); i++) {
            ImGui::PushID(static_cast<int>(i));
            bool selected = i == selectedCustomer_;
            if (ImGui::Selectable(customers_[i]->getName().c_str(), selected)) selectedCustomer_ = i;
            if (selected) ImGui::SetItemDefaultFocus();
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Switch customer");
    ImGui::SameLine();
    ImGui::SetCursorPosY(controlsTop + (rowHeight - 38.0f) * 0.5f);
    // Clear the form and open the new customer dialog
    if (ui::softButton("+ New customer##newCustomer", p.primary, ImVec2(newWidth, 38.0f))) {
        newName_[0] = '\0';
        newAddress_[0] = '\0';
        newDistanceKm_ = 1.0;
        newTopUp_ = 0.0;
        newCard_[0] = '\0';
        formError_.clear();
        openNewCustomer_ = true;
    }
    ImGui::SetCursorPosY(controlsTop + rowHeight + 6.0f);

    // Wallet balance and top-up button
    ImVec2 strip = ImGui::GetCursorScreenPos();
    const float stripHeight = 50.0f;
    ImGui::GetWindowDrawList()->AddRectFilled(strip, ImVec2(strip.x + innerWidth, strip.y + stripHeight),
                                              ui::u32(ui::withAlpha(p.teal, Theme::isDark() ? 0.16f : 0.09f)), 14.0f);
    float stripTop = ImGui::GetCursorPosY();
    ImGui::SetCursorPos(ImVec2(startX + 12.0f, stripTop + 9.0f));
    ui::icon(Icon::Wallet, 30.0f, p.teal);
    ImGui::SameLine(0.0f, 10.0f);
    ImGui::SetCursorPosY(stripTop + 4.0f);
    ImGui::BeginGroup();
    ui::pushSemibold(0.74f);
    ui::textMuted("WALLET BALANCE");
    ui::popFont();
    ui::pushBold(1.15f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() - 4.0f);
    ui::textColored(p.teal, money(customer.getWalletBalance()));
    ui::popFont();
    ImGui::EndGroup();
    ui::pushSemibold(0.95f);
    float topUpWidth = ImGui::CalcTextSize("+ Top up").x + 28.0f;
    ui::popFont();
    ui::sameLineAt(startX + innerWidth - topUpWidth - 8.0f);
    ImGui::SetCursorPosY(stripTop + (stripHeight - 36.0f) * 0.5f);
    if (ui::softButton("+ Top up##topUpOpen", p.teal, ImVec2(topUpWidth, 36.0f))) {
        topUpAmount_ = 100.0;
        topUpCard_[0] = '\0';
        topUpError_.clear();
        openTopUp_ = true;
    }
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Add money by card");
    ImGui::SetCursorPosY(stripTop + stripHeight);
    ImGui::Dummy(ImVec2(0, 0));   // ImGui needs an item after moving the cursor
    ui::endCard();
}

// Draws the category buttons and a grid of dish cards (Factory Method).
void GuiApp::drawMenuSection() {
    const Palette& p = Theme::colors();
    ui::sectionHeader("What are you craving?", "Factory Method");
    for (std::size_t i = 0; i < menu_.size(); i++) {
        if (i > 0) ImGui::SameLine(0.0f, 10.0f);
        const MenuFactory& factory = *menu_[i];
        std::vector<std::string> codes = factory.getItemCodes();
        if (categoryChip(factory.getCategoryName(), activeCategory_ == i, codes.empty() ? "" : codes.front())) {
            activeCategory_ = i;
        }
    }
    ImGui::Dummy(ImVec2(0, 6));

    // Dish cards for the chosen category
    const MenuFactory& factory = *menu_[activeCategory_];
    std::vector<std::string> codes = factory.getItemCodes();
    const float spacing = 14.0f;
    float available = ImGui::GetContentRegionAvail().x;
    int columns = std::max(1, static_cast<int>((available + spacing) / (190.0f + spacing)));
    float cardWidth = (available - spacing * static_cast<float>(columns - 1)) / static_cast<float>(columns);

    for (std::size_t i = 0; i < codes.size(); i++) {
        const std::string& code = codes[i];
        MenuItem* dish = factory.orderItem(code);   // Factory Method: made only to show name and price
        if (i % static_cast<std::size_t>(columns) != 0) {
            ImGui::SameLine(0.0f, spacing);
        }
        ImGui::PushID(code.c_str());
        ui::beginCard(cardWidth, 12.0f);
        float inner = ui::cardInnerWidth();
        float startX = ImGui::GetCursorPosX();

        // Dish picture
        ImVec2 art = ImGui::GetCursorScreenPos();
        ImGui::Dummy(ImVec2(inner, 108.0f));
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(art, ImVec2(art.x + inner, art.y + 108.0f), ImGui::GetColorU32(DishArt::tint(code)), 12.0f);
        DishArt::draw(dl, ImVec2(art.x + inner * 0.5f, art.y + 56.0f), 92.0f, code);
        ui::pushSemibold(0.72f);
        dl->AddText(ImVec2(art.x + 10.0f, art.y + 8.0f), ui::u32(p.textMuted), code.c_str());
        ui::popFont();

        // Name, price and + button
        ui::pushSemibold(1.0f);
        ui::textWrapped(dish->getName());
        ui::popFont();
        float priceY = ImGui::GetCursorPosY();
        ui::pushBold(1.2f);
        ImGui::SetCursorPosY(priceY + 4.0f);
        ui::textColored(p.primary, money(dish->getPrice()));
        ui::popFont();
        ui::sameLineAt(startX + inner - 38.0f);
        ImGui::SetCursorPosY(priceY);
        if (ui::iconButton(("##add" + code).c_str(), Icon::Plus, 38.0f, p.primary, WHITE)) {
            startCustomizing(factory, code);
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Customize and add to cart");
        ui::endCard();
        ImGui::PopID();
        delete dish;
    }
    ImGui::Dummy(ImVec2(0, 2));
    ui::textMutedWrapped("Each category is a MenuFactory: its createItem() picks the dish class, so this "
                         "window never creates a dish itself.");
}

// Draws the customer's orders, newest first, with a progress tracker (State + Observer).
void GuiApp::drawOrdersSection(Customer& customer) {
    const Palette& p = Theme::colors();
    std::vector<Order*> orders = manager_->getOrdersFor(&customer);
    ui::sectionHeader("Your orders", "State + Observer", orders.empty() ? -1 : static_cast<int>(orders.size()));
    if (orders.empty()) {
        ui::beginCard();
        ui::emptyState(Icon::Bag, "No orders yet", "Add something tasty, then place your order.");
        ui::endCard();
        return;
    }
    for (auto it = orders.rbegin(); it != orders.rend(); ++it) {   // newest first
        Order& order = **it;
        ImGui::PushID(order.getId());
        ui::beginCard();
        float inner = ui::cardInnerWidth();
        float startX = ImGui::GetCursorPosX();

        ui::pushBold(1.15f);
        ui::text("#" + std::to_string(order.getId()));
        ui::popFont();
        ImGui::SameLine();
        ui::statusPill(order.getStatus());
        ui::pushBold(1.15f);
        std::string total = money(order.getTotal());
        float totalWidth = ImGui::CalcTextSize(total.c_str()).x;
        ui::sameLineAt(startX + inner - totalWidth);
        ui::text(total);
        ui::popFont();

        ImGui::Dummy(ImVec2(0, 2));
        ui::orderTracker(order.getStatus(), inner);

        // Items and payment details
        std::string items;
        for (MenuItem* item : order.getItems()) {
            if (!items.empty()) items += "  \xC2\xB7  ";
            items += item->getDescription();
        }
        ui::textWrapped(items);
        ui::icon(order.getPaymentMethod().find('+') != std::string::npos ? Icon::Split : Icon::Wallet, 16.0f, p.textMuted);
        ImGui::SameLine(0.0f, 6.0f);
        ui::textMuted("Paid by " + order.getPaymentMethod() + "  \xC2\xB7  " + order.getDeliveryRule());
        // Cancel button (the State decides if it works)
        if (!order.isFinished()) {
            if (ui::softButton("Cancel order##cancel", p.danger)) cancelOrder(order);
            if (ImGui::IsItemHovered()) {
                ImGui::SetTooltip("Asks the order's current state. Only a placed order agrees.");
            }
        }
        ui::endCard();
        ImGui::PopID();
        ImGui::Dummy(ImVec2(0, 2));
    }
}

// Draws the customer's messages (Observer: CustomerNotifier). Unread ones are bold.
void GuiApp::drawNotificationsSection(Customer& customer) {
    const Palette& p = Theme::colors();
    int unread = customer.getUnreadCount();
    ui::sectionHeader("Notifications", "Observer: CustomerNotifier", unread > 0 ? unread : -1);
    ui::beginCard();
    const std::vector<Notification>& inbox = customer.getInbox();
    if (inbox.empty()) {
        ui::emptyState(Icon::Bell, "No notifications yet", "Order updates will show up here.");
        ui::endCard();
        return;
    }
    if (unread > 0 && ui::softButton("Mark all as read##markRead", p.primary, ImVec2(0, 32.0f))) {
        customer.markAllRead();
    }
    ImDrawList* dl = ImGui::GetWindowDrawList();
    for (auto it = inbox.rbegin(); it != inbox.rend(); ++it) {   // newest first
        ImVec2 row = ImGui::GetCursorScreenPos();
        dl->AddCircleFilled(ImVec2(row.x + 6.0f, row.y + 12.0f), 5.0f,
                            ui::u32(it->read ? p.border : p.primary));
        ImGui::Indent(22.0f);
        if (it->read) {
            ui::textMutedWrapped(it->message);
        } else {
            ui::pushSemibold(0.95f);
            ui::textWrapped(it->message);
            ui::popFont();
        }
        ui::pushRegular(0.78f);
        ui::textMuted(it->time);
        ui::popFont();
        ImGui::Unindent(22.0f);
    }
    ui::endCard();
}

// Draws the right panel: a scrolling cart and checkout, with the totals fixed at the bottom.
void GuiApp::drawCartPanel(Customer& customer) {
    const Palette& p = Theme::colors();
    ImVec2 available = ImGui::GetContentRegionAvail();
    ImVec2 a = ImGui::GetCursorScreenPos();
    a.y += 6.0f;
    ImGui::SetCursorScreenPos(a);
    ImVec2 size(available.x, available.y - 12.0f);
    ui::panelShadow(a, a + size, ImGui::GetStyle().ChildRounding);

    ImGui::PushStyleColor(ImGuiCol_ChildBg, p.surface);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16, 14));
    ImGui::BeginChild("cartPanel", size, ImGuiChildFlags_AlwaysUseWindowPadding);
    bool hasItems = !customer.getCart().empty();
    const ImGuiStyle& style = ImGui::GetStyle();
    // Room to keep for the totals at the bottom
    float footerHeight = hasItems ? ImGui::GetTextLineHeightWithSpacing() * 2.0f + ImGui::GetTextLineHeight() * 1.35f
                                        + 52.0f + style.ItemSpacing.y * 4.0f + 6.0f
                                  : 0.0f;
    ImGui::BeginChild("cartScroll", ImVec2(0, -footerHeight));
    drawCartSection(customer);
    drawCheckoutSection(customer);
    ImGui::EndChild();
    if (hasItems) drawCheckoutSummary(customer);   // always shown at the bottom
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

// Draws the cart items with a remove button each (Decorator: toppings show in the description).
void GuiApp::drawCartSection(Customer& customer) {
    const Palette& p = Theme::colors();
    const std::vector<MenuItem*>& cart = customer.getCart();
    ui::sectionHeader("Your cart", "Decorator", cart.empty() ? -1 : static_cast<int>(cart.size()));
    if (cart.empty()) {
        ImGui::Dummy(ImVec2(0, 20));
        ui::emptyState(Icon::Bag, "Your cart is empty", "Tap + on a dish to add it.");
        return;
    }
    const std::size_t none = static_cast<std::size_t>(-1);
    std::size_t removeIndex = none;
    for (std::size_t i = 0; i < cart.size(); i++) {
        MenuItem* item = cart[i];
        ImGui::PushID(static_cast<int>(i));
        float startX = ImGui::GetCursorPosX();
        float rowTop = ImGui::GetCursorPosY();
        float available = ImGui::GetContentRegionAvail().x;

        // Picture, description and price
        DishArt::badge(dishCode(item), 46.0f);
        ImGui::SameLine(0.0f, 12.0f);
        ImGui::BeginGroup();
        ImGui::PushTextWrapPos(startX + available - 44.0f);
        ui::pushSemibold(0.92f);
        ui::textWrapped(item->getDescription());
        ui::popFont();
        ImGui::PopTextWrapPos();
        ui::pushBold(0.95f);
        ui::textColored(p.primary, money(item->getPrice()));
        ui::popFont();
        ImGui::EndGroup();
        // Remove button on the right
        float rowBottom = ImGui::GetCursorPosY();
        ui::sameLineAt(startX + available - 30.0f);
        ImGui::SetCursorPosY(rowTop + 9.0f);
        if (ui::iconButton("##remove", Icon::Cross, 28.0f, ui::withAlpha(p.danger, 0.12f), p.danger)) removeIndex = i;
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Remove");
        ImGui::SetCursorPosY(std::max(rowBottom, rowTop + 50.0f));
        ImGui::PopID();
    }
    // Remove after the loop so the list does not change while drawing
    if (removeIndex != none) {
        std::string removed = cart[removeIndex]->getDescription();
        customer.removeFromCart(static_cast<int>(removeIndex));
        notify(true, "Removed " + removed);
    }
    if (ui::softButton("Clear cart##clear", p.textMuted, ImVec2(0, 30.0f))) {
        customer.clearCart();
        notify(true, "Cart cleared.");
    }
}

// Draws the delivery fee and payment choices (Strategy + Composite).
void GuiApp::drawCheckoutSection(Customer& customer) {
    const Palette& p = Theme::colors();
    if (customer.getCart().empty()) return;

    ImGui::Dummy(ImVec2(0, 8));
    ui::sectionHeader("Checkout", "Strategy + Composite");
    double subtotal = customer.getCartSubtotal();
    double total = subtotal + feeOptions_[static_cast<std::size_t>(feeChoice_)]->calculateFee(subtotal, customer.getDistanceKm());

    ui::icon(Icon::Pin, 16.0f, p.textMuted);
    ImGui::SameLine(0.0f, 4.0f);
    ui::textMuted("Deliver to " + customer.getAddress() + "  \xC2\xB7  " + kmText(customer.getDistanceKm()) + " km");
    // Strategy: one card per delivery fee rule
    const Icon feeIcons[] = {Icon::Scooter, Icon::Pin, Icon::Sparkle};
    for (std::size_t i = 0; i < feeOptions_.size(); i++) {
        const DeliveryFeeStrategy& option = *feeOptions_[i];
        ImGui::PushID(static_cast<int>(i));
        if (ui::optionCard("##fee", feeChoice_ == static_cast<int>(i), option.getDescription(),
                           money(option.calculateFee(subtotal, customer.getDistanceKm())), feeIcons[i % 3])) {
            feeChoice_ = static_cast<int>(i);
        }
        ImGui::PopID();
    }

    ImGui::Dummy(ImVec2(0, 4));
    ui::pushSemibold(0.95f);
    ui::text("Pay with");
    ui::popFont();
    // Strategy: payment method buttons
    if (ui::chip("Cash##pay0", paymentChoice_ == 0, Icon::Cash)) paymentChoice_ = 0;
    ImGui::SameLine(0.0f, 8.0f);
    if (ui::chip("Card##pay1", paymentChoice_ == 1, Icon::Card)) paymentChoice_ = 1;
    ImGui::SameLine(0.0f, 8.0f);
    std::string walletLabel = "Wallet " + money(customer.getWalletBalance()) + "##pay2";
    if (ui::chip(walletLabel.c_str(), paymentChoice_ == 2, Icon::Wallet)) paymentChoice_ = 2;
    if (ui::chip("Wallet + cash/card##pay3", paymentChoice_ == 3, Icon::Split)) paymentChoice_ = 3;

    bool cardNeeded = paymentChoice_ == 1;
    if (paymentChoice_ == 3) {   // Composite: part wallet, rest by cash or card
        double usable = roundToCents(std::min(customer.getWalletBalance(), total));
        ui::beginCard(0.0f, 14.0f, &p.surfaceAlt);
        if (usable <= 0) {
            // Empty wallet: offer a top-up
            ui::textColored(p.danger, "Your wallet is empty.");
            if (ui::softButton("+ Top up wallet##splitTopUp", p.teal)) {
                topUpAmount_ = 100.0;
                topUpCard_[0] = '\0';
                topUpError_.clear();
                openTopUp_ = true;
            }
        } else {
            // Slider for how much to take from the wallet
            if (!(walletShare_ > 0) || walletShare_ > usable) walletShare_ = usable;
            float startX = ImGui::GetCursorPosX();
            float inner = ui::cardInnerWidth();
            ui::pushSemibold(0.95f);
            ui::text("From your wallet");
            ui::popFont();
            ui::pushBold(1.05f);
            std::string share = money(walletShare_);
            ui::sameLineAt(startX + inner - ImGui::CalcTextSize(share.c_str()).x);
            ui::textColored(p.primary, share);
            ui::popFont();
            ImGui::SetNextItemWidth(inner);
            const double minShare = 0.01;
            ImGui::PushStyleColor(ImGuiCol_FrameBg, p.surface);                         // slider track colours
            ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ui::mix(p.surface, p.primary, 0.08f));
            ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ui::mix(p.surface, p.primary, 0.14f));
            ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 22.0f);
            if (ImGui::SliderScalar("##walletShare", ImGuiDataType_Double, &walletShare_, &minShare, &usable, "%.2f")) {
                walletShare_ = roundToCents(walletShare_);
            }
            ImGui::PopStyleVar();
            ImGui::PopStyleColor(3);
            ui::textMuted("Drag, or Ctrl+click to type. Up to " + money(usable) + ".");
            // How to pay the rest
            double rest = roundToCents(total - walletShare_);
            if (rest > 0) {
                ImGui::AlignTextToFramePadding();
                ui::text("Rest " + money(rest) + " by");
                ImGui::SameLine();
                if (ui::chip("Cash##rest", restChoice_ == 0, Icon::Cash)) restChoice_ = 0;
                ImGui::SameLine(0.0f, 8.0f);
                if (ui::chip("Card##rest", restChoice_ == 1, Icon::Card)) restChoice_ = 1;
                cardNeeded = restChoice_ == 1;
            } else {
                ui::textColored(p.success, "Your wallet covers the whole total.");
            }
        }
        ui::endCard();
    }
    // Card number field, only when paying by card
    if (cardNeeded) {
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##card", "Card number: 16 digits, test only (4242 4242 4242 4242)",
                                 cardNumber_, sizeof cardNumber_);
        if (!cardFieldShown_) ImGui::SetScrollHereY(1.0f);   // scroll the new field into view
    }
    cardFieldShown_ = cardNeeded;
    ImGui::Dummy(ImVec2(0, 4));
}

// Draws the subtotal, delivery fee, total and the "Place order" button.
void GuiApp::drawCheckoutSummary(Customer& customer) {
    const Palette& p = Theme::colors();
    double subtotal = customer.getCartSubtotal();
    double fee = feeOptions_[static_cast<std::size_t>(feeChoice_)]->calculateFee(subtotal, customer.getDistanceKm());
    double total = subtotal + fee;

    ImGui::Separator();
    ui::textMuted("Subtotal");
    ImGui::SameLine();
    ui::textRight(money(subtotal));
    ui::textMuted("Delivery");
    ImGui::SameLine();
    ui::textRight(money(fee));
    ui::pushBold(1.3f);
    ui::text("Total");
    ImGui::SameLine();
    ui::textRight(money(total), &p.primary);
    ui::popFont();
    std::string label = "Place order  \xC2\xB7  " + money(total) + "##placeOrder";
    if (ui::primaryButton(label.c_str(), ImVec2(-1.0f, 50.0f))) {
        placeOrder(customer);
    }
}

}  // namespace gui
}  // namespace quickbite
