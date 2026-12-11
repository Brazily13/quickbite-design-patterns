#include "gui/GuiApp.h"

#include <algorithm>
#include <cctype>
#include <cfloat>
#include <cstdio>
#include <stdexcept>
#include <utility>

#include "imgui.h"

#include "core/OrderManager.h"
#include "core/SeedData.h"
#include "delivery/DeliveryFeeStrategies.h"
#include "menu/factory/CategoryFactories.h"
#include "order/state/OrderStates.h"
#include "payment/CheckoutService.h"
#include "payment/PaymentStrategies.h"
#include "payment/SplitPayment.h"
#include "payment/WalletTopUpService.h"
#include "util/Format.h"

namespace quickbite {
namespace gui {

namespace {

// ---------------- Colours ----------------

const ImVec4 ACCENT(0.96f, 0.58f, 0.20f, 1.0f);        // QuickBite orange
const ImVec4 GOOD(0.42f, 0.82f, 0.48f, 1.0f);
const ImVec4 BAD(0.96f, 0.45f, 0.45f, 1.0f);
const ImVec4 PATTERN(0.52f, 0.74f, 1.00f, 1.0f);       // labels that name a design pattern
const ImVec4 GREEN_BUTTON(0.27f, 0.66f, 0.40f, 1.0f);
const ImVec4 RED_BUTTON(0.78f, 0.33f, 0.33f, 1.0f);

ImVec4 statusColor(const std::string& status) {
    if (status == "PLACED")           return ImVec4(0.48f, 0.72f, 1.00f, 1.0f);
    if (status == "PREPARING")        return ImVec4(1.00f, 0.68f, 0.30f, 1.0f);
    if (status == "READY_FOR_PICKUP") return ImVec4(1.00f, 0.88f, 0.36f, 1.0f);
    if (status == "OUT_FOR_DELIVERY") return ImVec4(0.78f, 0.60f, 1.00f, 1.0f);
    if (status == "DELIVERED")        return GOOD;
    if (status == "CANCELLED")        return ImVec4(0.62f, 0.62f, 0.66f, 1.0f);
    return ImGui::GetStyle().Colors[ImGuiCol_Text];
}

// ---------------- Small drawing helpers ----------------

float baseFontSize() {
    return ImGui::GetStyle().FontSizeBase;
}

void text(const std::string& value) {
    ImGui::TextUnformatted(value.c_str());
}

void coloredText(const ImVec4& color, const std::string& value) {
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    ImGui::TextUnformatted(value.c_str());
    ImGui::PopStyleColor();
}

void mutedText(const std::string& value) {
    coloredText(ImGui::GetStyle().Colors[ImGuiCol_TextDisabled], value);
}

void wrappedText(const std::string& value) {
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(value.c_str());
    ImGui::PopTextWrapPos();
}

void mutedWrapped(const std::string& value) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
    wrappedText(value);
    ImGui::PopStyleColor();
}

void rightAlignedText(const std::string& value, const ImVec4* color = nullptr) {
    float space = ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize(value.c_str()).x;
    if (space > 0) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + space);
    }
    if (color) coloredText(*color, value);
    else text(value);
}

/** "label ............ value" on one line. */
void labelValueRow(const std::string& label, const std::string& value) {
    text(label);
    ImGui::SameLine();
    rightAlignedText(value);
}

/** A section title followed by the design pattern it shows, e.g. "Cart    Decorator". */
void sectionTitle(const std::string& title, const char* pattern) {
    ImGui::Spacing();
    ImGui::PushFont(nullptr, baseFontSize() * 1.25f);
    float titleSize = ImGui::GetFontSize();
    text(title);
    ImGui::PopFont();
    if (pattern) {
        ImGui::SameLine(0.0f, ImGui::GetFontSize());
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + (titleSize - ImGui::GetFontSize()) * 0.6f);
        coloredText(PATTERN, pattern);
    }
    ImGui::Separator();
    ImGui::Spacing();
}

bool colorButton(const char* label, const ImVec4& color, const ImVec2& size = ImVec2(0, 0)) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(color.x * 0.85f, color.y * 0.85f, color.z * 0.85f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, color);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(color.x * 0.70f, color.y * 0.70f, color.z * 0.70f, 1.0f));
    bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
}

void statCard(const char* label, const std::string& value, const ImVec4& color, float width) {
    ImGui::BeginChild(label, ImVec2(width, ImGui::GetFontSize() * 4.3f), ImGuiChildFlags_Borders,
                      ImGuiWindowFlags_NoScrollbar);
    mutedText(label);
    ImGui::PushFont(nullptr, baseFontSize() * 1.8f);
    coloredText(color, value);
    ImGui::PopFont();
    ImGui::EndChild();
}

ImGuiTableFlags tableFlags() {
    return ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersInnerH
           | ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_PadOuterX;
}

// ---------------- Text helpers ----------------

std::string kmText(double km) {   // 4 -> "4.0", 2.5 -> "2.5", 0.15 -> "0.15"
    char buffer[32];
    std::snprintf(buffer, sizeof buffer, "%.2f", km);
    std::string value = buffer;
    while (value.size() > 1 && value.back() == '0' && value[value.size() - 2] != '.') {
        value.pop_back();
    }
    return value;
}

std::string orderRef(const Order& order) {
    return "#" + std::to_string(order.getId());
}

std::string itemList(const Order& order) {
    std::string list;
    for (const MenuItemPtr& item : order.getItems()) {
        if (!list.empty()) list += "\n";
        list += item->getDescription();
    }
    return list;
}

int characterCount(const std::string& value) {   // UTF-8 letters, not bytes
    int count = 0;
    for (unsigned char c : value) {
        if ((c & 0xC0) != 0x80) count++;
    }
    return count;
}

std::string lowercase(std::string value) {
    for (char& c : value) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return value;
}

}  // namespace

// =============================================================================================
// Setup
// =============================================================================================

GuiApp::GuiApp() : manager_(OrderManager::getInstance()), liveFeed_(std::make_shared<GuiLiveFeed>()) {
    menu_.push_back(std::make_unique<MainCourseFactory>());
    menu_.push_back(std::make_unique<SideFactory>());
    menu_.push_back(std::make_unique<DrinkFactory>());
    menu_.push_back(std::make_unique<DessertFactory>());

    feeOptions_.push_back(std::make_shared<FlatFee>(20.00));
    feeOptions_.push_back(std::make_shared<DistanceBasedFee>(5.00, 10.00));
    feeOptions_.push_back(std::make_shared<FreeAboveThreshold>(300.00, 25.00));

    SeedData::load(customers_);
    manager_.addGlobalObserver(liveFeed_);   // from now on every status change reaches the live feed
}

void GuiApp::applyStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark(&style);

    style.FontSizeBase = 17.0f;
    style.WindowPadding = ImVec2(14, 12);
    style.FramePadding = ImVec2(10, 6);
    style.ItemSpacing = ImVec2(10, 8);
    style.ItemInnerSpacing = ImVec2(8, 6);
    style.CellPadding = ImVec2(8, 6);
    style.ScrollbarSize = 14;
    style.WindowRounding = 0;
    style.ChildRounding = 8;
    style.PopupRounding = 8;
    style.FrameRounding = 6;
    style.GrabRounding = 6;
    style.TabRounding = 6;
    style.ScrollbarRounding = 8;
    style.WindowBorderSize = 0;
    style.ChildBorderSize = 1;
    style.PopupBorderSize = 1;

    ImVec4* c = style.Colors;
    c[ImGuiCol_WindowBg] = ImVec4(0.105f, 0.105f, 0.125f, 1.0f);
    c[ImGuiCol_ChildBg] = ImVec4(0.135f, 0.135f, 0.160f, 1.0f);
    c[ImGuiCol_PopupBg] = ImVec4(0.150f, 0.150f, 0.180f, 1.0f);
    c[ImGuiCol_Border] = ImVec4(0.250f, 0.250f, 0.300f, 1.0f);
    c[ImGuiCol_TitleBg] = ImVec4(0.160f, 0.160f, 0.190f, 1.0f);
    c[ImGuiCol_TitleBgActive] = ImVec4(0.560f, 0.300f, 0.080f, 1.0f);
    c[ImGuiCol_ModalWindowDimBg] = ImVec4(0.000f, 0.000f, 0.000f, 0.55f);
    c[ImGuiCol_FrameBg] = ImVec4(0.200f, 0.200f, 0.240f, 1.0f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.260f, 0.260f, 0.310f, 1.0f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.300f, 0.300f, 0.360f, 1.0f);
    c[ImGuiCol_Button] = ImVec4(0.800f, 0.440f, 0.120f, 0.90f);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.960f, 0.580f, 0.200f, 1.0f);
    c[ImGuiCol_ButtonActive] = ImVec4(0.700f, 0.380f, 0.100f, 1.0f);
    c[ImGuiCol_Header] = ImVec4(0.800f, 0.440f, 0.120f, 0.45f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.900f, 0.520f, 0.180f, 0.65f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.960f, 0.580f, 0.200f, 0.85f);
    c[ImGuiCol_Tab] = ImVec4(0.180f, 0.180f, 0.220f, 1.0f);
    c[ImGuiCol_TabHovered] = ImVec4(0.960f, 0.580f, 0.200f, 0.85f);
    c[ImGuiCol_TabSelected] = ImVec4(0.800f, 0.440f, 0.120f, 1.0f);
    c[ImGuiCol_TabSelectedOverline] = ImVec4(1.000f, 0.700f, 0.350f, 1.0f);
    c[ImGuiCol_TabDimmed] = ImVec4(0.180f, 0.180f, 0.220f, 1.0f);
    c[ImGuiCol_TabDimmedSelected] = ImVec4(0.600f, 0.340f, 0.100f, 1.0f);
    c[ImGuiCol_CheckMark] = ImVec4(1.000f, 0.640f, 0.260f, 1.0f);
    c[ImGuiCol_SliderGrab] = ImVec4(0.960f, 0.580f, 0.200f, 1.0f);
    c[ImGuiCol_Separator] = ImVec4(0.280f, 0.280f, 0.330f, 1.0f);
    c[ImGuiCol_TableHeaderBg] = ImVec4(0.190f, 0.190f, 0.230f, 1.0f);
    c[ImGuiCol_TableRowBgAlt] = ImVec4(1.000f, 1.000f, 1.000f, 0.03f);
    c[ImGuiCol_TextSelectedBg] = ImVec4(0.960f, 0.580f, 0.200f, 0.35f);
    c[ImGuiCol_NavCursor] = ImVec4(1.000f, 0.640f, 0.260f, 1.0f);
    c[ImGuiCol_TextDisabled] = ImVec4(0.600f, 0.610f, 0.660f, 1.0f);
}

// =============================================================================================
// Frame layout:  top bar / [tabs | live feed] / status bar
// =============================================================================================

void GuiApp::drawFrame() {
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove
                             | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus
                             | ImGuiWindowFlags_NoScrollWithMouse;
    ImGui::Begin("QuickBite", nullptr, flags);

    drawTopBar();

    const ImGuiStyle& style = ImGui::GetStyle();
    float statusBarHeight = ImGui::GetTextLineHeight() + style.ItemSpacing.y * 2.0f + 1.0f;
    float feedWidth = ImGui::GetFontSize() * 17.0f;
    ImVec2 available = ImGui::GetContentRegionAvail();
    float bodyHeight = available.y - statusBarHeight;

    ImGui::BeginChild("body", ImVec2(available.x - feedWidth - style.ItemSpacing.x, bodyHeight));
    if (ImGui::BeginTabBar("roles")) {
        if (ImGui::BeginTabItem("Customer")) {
            drawCustomerTab();
            ImGui::EndTabItem();
        }
        std::string kitchen = "Kitchen (" + std::to_string(manager_.getKitchenDisplay().getQueue().size()) + ")###kitchen";
        if (ImGui::BeginTabItem(kitchen.c_str())) {
            drawKitchenTab();
            ImGui::EndTabItem();
        }
        std::string driver = "Driver (" + std::to_string(manager_.getDriverDispatcher().getPickups().size()) + ")###driver";
        if (ImGui::BeginTabItem(driver.c_str())) {
            drawDriverTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Admin")) {
            drawAdminTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("How it works")) {
            drawPatternsTab();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::EndChild();

    ImGui::SameLine();
    ImGui::BeginChild("feed", ImVec2(0, bodyHeight), ImGuiChildFlags_Borders);
    drawLiveFeed();
    ImGui::EndChild();

    drawStatusBar();

    // Popups are opened here, at window level, so their IDs match no matter which tab asked.
    if (openCustomize_) {
        ImGui::OpenPopup("Customize item");
        openCustomize_ = false;
    }
    drawCustomizePopup();
    if (openNewCustomer_) {
        ImGui::OpenPopup("New customer");
        openNewCustomer_ = false;
    }
    drawNewCustomerPopup();
    if (openTopUp_) {
        ImGui::OpenPopup("Top up wallet");
        openTopUp_ = false;
    }
    drawTopUpPopup();

    ImGui::End();
}

void GuiApp::drawTopBar() {
    ImGui::PushFont(nullptr, baseFontSize() * 1.9f);
    float titleSize = ImGui::GetFontSize();
    coloredText(ACCENT, "QuickBite");
    ImGui::PopFont();

    ImGui::SameLine(0.0f, ImGui::GetFontSize());
    float textY = ImGui::GetCursorPosY() + (titleSize - ImGui::GetFontSize()) * 0.62f;
    ImGui::SetCursorPosY(textY);
    mutedText("Food Ordering & Delivery System");

    std::string stats = "Orders " + std::to_string(manager_.getAllOrders().size())
                        + "     Active " + std::to_string(manager_.countActive())
                        + "     Customers " + std::to_string(customers_.size());
    ImGui::SameLine();
    ImGui::SetCursorPosY(textY);
    rightAlignedText(stats);
    ImGui::Separator();
}

void GuiApp::drawLiveFeed() {
    ImGui::PushFont(nullptr, baseFontSize() * 1.25f);
    text("Live feed");
    ImGui::PopFont();
    coloredText(PATTERN, "Observer: GuiLiveFeed");
    mutedWrapped("The latest status of each order. When an order changes, its line updates and moves to the top.");
    ImGui::Separator();
    ImGui::Spacing();

    const std::vector<GuiLiveFeed::Entry>& entries = liveFeed_->getEntries();
    if (entries.empty()) {
        mutedWrapped("Nothing yet. Place an order, or move one forward in the Kitchen or Driver tab.");
        return;
    }
    for (auto it = entries.rbegin(); it != entries.rend(); ++it) {   // newest first
        mutedText(it->time);
        ImGui::SameLine();
        wrappedText("#" + std::to_string(it->orderId) + "  " + it->customer);
        ImGui::Indent();
        coloredText(statusColor(it->status), it->status);
        ImGui::Unindent();
        ImGui::Spacing();
    }
}

void GuiApp::drawStatusBar() {
    ImGui::Separator();
    if (message_.empty()) {
        mutedText("Ready. The \"How it works\" tab shows where each design pattern appears in this window.");
    } else {
        coloredText(messageOk_ ? GOOD : BAD, std::string(messageOk_ ? "[OK] " : "[X] ") + message_);
    }
}

// =============================================================================================
// Customer tab
// =============================================================================================

void GuiApp::drawCustomerTab() {
    Customer& customer = *customers_[selectedCustomer_];

    ImGui::AlignTextToFramePadding();
    text("Customer");
    ImGui::SameLine();
    float longestName = ImGui::GetFontSize() * 8.0f;   // the picker grows to fit the longest name
    for (const auto& c : customers_) {
        longestName = std::max(longestName, ImGui::CalcTextSize(c->getName().c_str()).x);
    }
    ImGui::SetNextItemWidth(longestName + ImGui::GetFrameHeight() + ImGui::GetStyle().FramePadding.x * 3.0f);
    if (ImGui::BeginCombo("##customer", customer.getName().c_str())) {
        for (std::size_t i = 0; i < customers_.size(); i++) {
            ImGui::PushID(static_cast<int>(i));
            bool selected = i == selectedCustomer_;
            if (ImGui::Selectable(customers_[i]->getName().c_str(), selected)) {
                selectedCustomer_ = i;
            }
            if (selected) ImGui::SetItemDefaultFocus();
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    if (ImGui::Button("+ New customer")) {
        newName_[0] = '\0';
        newAddress_[0] = '\0';
        newDistanceKm_ = 1.0;
        newTopUp_ = 0.0;
        newCard_[0] = '\0';
        formError_.clear();
        openNewCustomer_ = true;
    }
    ImGui::SameLine(0.0f, ImGui::GetFontSize());
    ImGui::AlignTextToFramePadding();
    mutedText(customer.getAddress() + " (" + kmText(customer.getDistanceKm()) + " km)");
    ImGui::SameLine(0.0f, ImGui::GetFontSize());
    text("Wallet " + money(customer.getWalletBalance()));
    ImGui::SameLine();
    if (ImGui::Button("Top up")) {
        topUpAmount_ = 100.0;
        topUpCard_[0] = '\0';
        topUpError_.clear();
        openTopUp_ = true;
    }

    ImGui::Spacing();
    float leftWidth = ImGui::GetContentRegionAvail().x * 0.56f;
    ImGui::BeginChild("customerLeft", ImVec2(leftWidth, 0));
    drawMenuSection();
    drawOrdersSection(customer);
    drawNotificationsSection(customer);
    ImGui::EndChild();

    ImGui::SameLine();
    ImGui::BeginChild("customerRight", ImVec2(0, 0), ImGuiChildFlags_Borders);
    bool hasItems = !customer.getCart().isEmpty();
    const ImGuiStyle& style = ImGui::GetStyle();
    float footerHeight = hasItems ? ImGui::GetTextLineHeight() * 3.4f + ImGui::GetFrameHeight() * 1.3f
                                        + style.ItemSpacing.y * 5.0f
                                  : 0.0f;
    ImGui::BeginChild("cartAndOptions", ImVec2(0, -footerHeight));
    drawCartSection(customer);
    drawCheckoutSection(customer);
    ImGui::EndChild();
    if (hasItems) {
        drawCheckoutSummary(customer);   // always visible, however long the options get
    }
    ImGui::EndChild();
}

void GuiApp::drawMenuSection() {
    sectionTitle("Menu", "Factory Method");
    if (!ImGui::BeginTabBar("categories")) return;
    for (const auto& factory : menu_) {
        if (!ImGui::BeginTabItem(factory->getCategoryName().c_str())) continue;
        if (ImGui::BeginTable("dishes", 4, tableFlags())) {
            ImGui::TableSetupColumn("Code", ImGuiTableColumnFlags_WidthFixed);
            ImGui::TableSetupColumn("Dish", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Price", ImGuiTableColumnFlags_WidthFixed);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);
            ImGui::TableHeadersRow();
            for (const auto& entry : factory->getMenu()) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                mutedText(entry.first);
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                text(entry.second->getName());
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                rightAlignedText(money(entry.second->getPrice()));
                ImGui::TableNextColumn();
                ImGui::PushID(entry.first.c_str());
                if (ImGui::Button("Add...")) {
                    startCustomizing(*factory, entry.first);
                }
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
        mutedWrapped("Each tab is a MenuCategoryFactory. Its createItem() decides which dish class to build, "
                     "so this window never creates a dish itself.");
        ImGui::EndTabItem();
    }
    ImGui::EndTabBar();
}

void GuiApp::drawOrdersSection(Customer& customer) {
    sectionTitle("My orders", "State + Observer");
    std::vector<Order*> orders = manager_.getOrdersFor(customer);
    if (orders.empty()) {
        mutedText("No orders yet. Add dishes, then place the order on the right.");
        return;
    }
    if (ImGui::BeginTable("myOrders", 5, tableFlags())) {
        ImGui::TableSetupColumn("Order", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Items", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Total", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableHeadersRow();
        for (auto it = orders.rbegin(); it != orders.rend(); ++it) {   // newest first
            Order& order = **it;
            ImGui::PushID(order.getId());
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            text(orderRef(order));
            ImGui::TableNextColumn();
            coloredText(statusColor(order.getStatus()), order.getStatus());
            ImGui::TableNextColumn();
            wrappedText(itemList(order));
            ImGui::TableNextColumn();
            rightAlignedText(money(order.getTotal()));
            const ImVec4 muted = ImGui::GetStyle().Colors[ImGuiCol_TextDisabled];
            rightAlignedText(order.getPaymentMethod(), &muted);
            ImGui::TableNextColumn();
            if (!order.isFinished() && colorButton("Cancel", RED_BUTTON)) {
                cancelOrder(order);
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    mutedWrapped("Cancel asks the order's current state. Only a PLACED order agrees; the others refuse and say why.");
}

void GuiApp::drawCartSection(Customer& customer) {
    Cart& cart = customer.getCart();
    sectionTitle("Cart (" + std::to_string(cart.size()) + ")", "Decorator");
    if (cart.isEmpty()) {
        mutedWrapped("Your cart is empty. Click Add... next to a dish.");
        return;
    }
    const std::size_t none = static_cast<std::size_t>(-1);
    std::size_t removeIndex = none;
    if (ImGui::BeginTable("cart", 3, tableFlags())) {
        ImGui::TableSetupColumn("Item", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Price", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);
        for (std::size_t i = 0; i < cart.size(); i++) {
            const MenuItemPtr& item = cart.getItems()[i];
            ImGui::PushID(static_cast<int>(i));
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            wrappedText(item->getDescription());
            ImGui::TableNextColumn();
            rightAlignedText(money(item->getPrice()));
            ImGui::TableNextColumn();
            if (ImGui::SmallButton("Remove")) removeIndex = i;
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (removeIndex != none) {
        MenuItemPtr removed = cart.remove(removeIndex);
        setMessage(true, "Removed: " + removed->getDescription());
    }
    if (ImGui::SmallButton("Clear cart")) {
        cart.clear();
        setMessage(true, "Cart cleared.");
    }
}

void GuiApp::drawCheckoutSection(Customer& customer) {
    Cart& cart = customer.getCart();
    sectionTitle("Checkout", "Strategy + Composite");
    if (cart.isEmpty()) {
        mutedWrapped("Delivery and payment options appear here once the cart has something in it.");
        return;
    }
    Order preview(customer, cart.getItems());   // never placed: only used to price the options

    mutedText("Delivery to " + customer.getAddress() + " (" + kmText(customer.getDistanceKm()) + " km)");
    for (std::size_t i = 0; i < feeOptions_.size(); i++) {
        const DeliveryFeeStrategy& option = *feeOptions_[i];
        ImGui::PushID(static_cast<int>(i));
        ImGui::RadioButton(option.getDescription().c_str(), &feeChoice_, static_cast<int>(i));
        ImGui::SameLine();
        rightAlignedText(money(option.calculateFee(preview)));
        ImGui::PopID();
    }

    CheckoutService pricing;
    pricing.setDeliveryFeeStrategy(feeOptions_[static_cast<std::size_t>(feeChoice_)]);
    double total = pricing.calculateTotal(preview);

    ImGui::Spacing();
    mutedText("Pay with");
    float secondColumn = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x * 0.5f;
    ImGui::RadioButton("Cash on delivery", &paymentChoice_, 0);
    ImGui::SameLine(secondColumn);
    ImGui::RadioButton("Card (simulated)###card", &paymentChoice_, 1);
    std::string walletLabel = "Wallet (" + money(customer.getWalletBalance()) + ")###wallet";
    ImGui::RadioButton(walletLabel.c_str(), &paymentChoice_, 2);
    ImGui::SameLine(secondColumn);
    ImGui::RadioButton("Wallet + cash/card###split", &paymentChoice_, 3);

    bool cardNeeded = paymentChoice_ == 1;
    if (paymentChoice_ == 3) {   // Composite: part from the wallet, the rest by cash or card
        double usable = roundToCents(std::min(customer.getWalletBalance(), total));
        ImGui::Indent();
        if (usable <= 0) {
            coloredText(BAD, "The wallet is empty. Click Top up first.");
        } else {
            if (!(walletShare_ > 0) || walletShare_ > usable) walletShare_ = usable;
            ImGui::AlignTextToFramePadding();
            text("From wallet");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(ImGui::GetFontSize() * 9.0f);
            if (ImGui::InputDouble("##walletShare", &walletShare_, 10.0, 50.0, "%.2f")) {
                walletShare_ = std::max(0.01, std::min(roundToCents(walletShare_), usable));
            }
            ImGui::SameLine();
            mutedText("max " + money(usable));
            double rest = roundToCents(total - walletShare_);
            if (rest > 0) {
                ImGui::AlignTextToFramePadding();
                text("Rest " + money(rest) + " by");
                ImGui::SameLine();
                ImGui::RadioButton("Cash##rest", &restChoice_, 0);
                ImGui::SameLine();
                ImGui::RadioButton("Card##rest", &restChoice_, 1);
                cardNeeded = restChoice_ == 1;
            } else {
                mutedText("The wallet covers the whole total.");
            }
        }
        ImGui::Unindent();
    }
    if (cardNeeded) {
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##card", "Card number: 16 digits, test only (4242 4242 4242 4242)",
                                 cardNumber_, sizeof cardNumber_);
        if (!cardFieldShown_) {
            ImGui::SetScrollHereY(1.0f);   // scroll so the new card field is in view
        }
    }
    cardFieldShown_ = cardNeeded;
}

void GuiApp::drawCheckoutSummary(Customer& customer) {
    Order preview(customer, customer.getCart().getItems());
    CheckoutService pricing;
    pricing.setDeliveryFeeStrategy(feeOptions_[static_cast<std::size_t>(feeChoice_)]);

    ImGui::Separator();
    labelValueRow("Subtotal", money(preview.getSubtotal()));
    labelValueRow("Delivery fee", money(pricing.calculateDeliveryFee(preview)));
    ImGui::PushFont(nullptr, baseFontSize() * 1.3f);
    labelValueRow("TOTAL", money(pricing.calculateTotal(preview)));
    ImGui::PopFont();
    if (colorButton("Place order", GREEN_BUTTON, ImVec2(-FLT_MIN, ImGui::GetFrameHeight() * 1.3f))) {
        placeOrder(customer);
    }
}

void GuiApp::drawNotificationsSection(Customer& customer) {
    int unread = customer.getUnreadCount();
    std::string title = "Notifications";
    if (unread > 0) title += " (" + std::to_string(unread) + " new)";
    sectionTitle(title, "Observer");

    const std::vector<Notification>& inbox = customer.getInbox();
    if (inbox.empty()) {
        mutedText("No notifications yet.");
        return;
    }
    if (unread > 0 && ImGui::SmallButton("Mark all as read")) {
        customer.markAllRead();
    }
    for (auto it = inbox.rbegin(); it != inbox.rend(); ++it) {   // newest first
        mutedText(it->getTimeText());
        ImGui::SameLine();
        if (!it->isRead()) {
            coloredText(ACCENT, "new");
            ImGui::SameLine();
            wrappedText(it->getMessage());
        } else {
            mutedWrapped(it->getMessage());
        }
    }
}

// =============================================================================================
// Kitchen, Driver, Admin, How it works
// =============================================================================================

void GuiApp::drawKitchenTab() {
    sectionTitle("Kitchen queue", "Observer: KitchenDisplay  +  State");
    mutedWrapped("Orders are listed here while they are PLACED or PREPARING. The KitchenDisplay observer keeps this "
                 "list up to date. The buttons call order.next() and order.cancel(); the order's current state "
                 "decides what happens.");
    ImGui::Spacing();

    std::vector<Order*> queue = manager_.getKitchenDisplay().getQueue();
    if (queue.empty()) {
        mutedText("(no orders in the queue)");
        return;
    }
    if (ImGui::BeginTable("kitchen", 5, tableFlags())) {
        ImGui::TableSetupColumn("Order", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Customer", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Items", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableHeadersRow();
        for (Order* order : queue) {
            ImGui::PushID(order->getId());
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            text(orderRef(*order));
            ImGui::TableNextColumn();
            text(order->getCustomer().getName());
            ImGui::TableNextColumn();
            coloredText(statusColor(order->getStatus()), order->getStatus());
            ImGui::TableNextColumn();
            wrappedText(itemList(*order));
            ImGui::TableNextColumn();
            const char* next = order->isIn<PlacedState>() ? "Start preparing" : "Mark ready";
            if (ImGui::Button(next)) advanceOrder(*order);
            ImGui::SameLine();
            if (colorButton("Cancel", RED_BUTTON)) cancelOrder(*order);
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

void GuiApp::drawDriverTab() {
    sectionTitle("Pickups", "Observer: DriverDispatcher  +  State");
    mutedWrapped("Orders appear here once the kitchen marks them ready, and leave the list when they are delivered. "
                 "The DriverDispatcher observer keeps this list.");
    ImGui::Spacing();

    std::vector<Order*> pickups = manager_.getDriverDispatcher().getPickups();
    if (pickups.empty()) {
        mutedText("(nothing to deliver right now)");
        return;
    }
    if (ImGui::BeginTable("driver", 6, tableFlags())) {
        ImGui::TableSetupColumn("Order", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Customer", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Deliver to", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Total", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableHeadersRow();
        const ImVec4 muted = ImGui::GetStyle().Colors[ImGuiCol_TextDisabled];
        for (Order* order : pickups) {
            const Customer& customer = order->getCustomer();
            ImGui::PushID(order->getId());
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            text(orderRef(*order));
            ImGui::TableNextColumn();
            text(customer.getName());
            ImGui::TableNextColumn();
            wrappedText(customer.getAddress());
            mutedText(kmText(customer.getDistanceKm()) + " km");
            ImGui::TableNextColumn();
            rightAlignedText(money(order->getTotal()));
            rightAlignedText(order->getPaymentMethod(), &muted);
            ImGui::TableNextColumn();
            coloredText(statusColor(order->getStatus()), order->getStatus());
            ImGui::TableNextColumn();
            const char* next = order->isIn<ReadyForPickupState>() ? "Pick up" : "Mark delivered";
            if (ImGui::Button(next)) advanceOrder(*order);
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

void GuiApp::drawAdminTab() {
    const SalesReport& report = manager_.getSalesReport();
    sectionTitle("Sales report", "Singleton: OrderManager  +  Observer: SalesReport");

    float spacing = ImGui::GetStyle().ItemSpacing.x;
    float cardWidth = (ImGui::GetContentRegionAvail().x - spacing * 4.0f) / 5.0f;
    const ImVec4 plain = ImGui::GetStyle().Colors[ImGuiCol_Text];
    statCard("Orders", std::to_string(manager_.getAllOrders().size()), plain, cardWidth);
    ImGui::SameLine();
    statCard("Active", std::to_string(manager_.countActive()), ACCENT, cardWidth);
    ImGui::SameLine();
    statCard("Delivered", std::to_string(report.getDeliveredCount()), GOOD, cardWidth);
    ImGui::SameLine();
    statCard("Cancelled", std::to_string(report.getCancelledCount()), statusColor("CANCELLED"), cardWidth);
    ImGui::SameLine();
    statCard("Revenue", money(report.getRevenue()), GOOD, cardWidth);

    std::string byPayment = "Revenue by payment method:   ";
    if (report.getRevenueByPayment().empty()) byPayment += "-";
    for (const auto& entry : report.getRevenueByPayment()) {
        byPayment += entry.first + " " + money(entry.second) + "     ";
    }
    mutedText(byPayment);

    sectionTitle("All orders", nullptr);
    std::vector<Order*> orders = manager_.getAllOrders();
    if (ImGui::BeginTable("allOrders", 8, tableFlags())) {
        ImGui::TableSetupColumn("Order", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Customer", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Subtotal", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Delivery", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Delivery rule", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Total", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Payment", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableHeadersRow();
        for (const Order* order : orders) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            text(orderRef(*order));
            ImGui::TableNextColumn();
            text(order->getCustomer().getName());
            ImGui::TableNextColumn();
            coloredText(statusColor(order->getStatus()), order->getStatus());
            ImGui::TableNextColumn();
            rightAlignedText(money(order->getSubtotal()));
            ImGui::TableNextColumn();
            rightAlignedText(money(order->getDeliveryFee()));
            ImGui::TableNextColumn();
            mutedText(order->getDeliveryRule());
            ImGui::TableNextColumn();
            rightAlignedText(money(order->getTotal()));
            ImGui::TableNextColumn();
            text(order->getPaymentMethod());
        }
        ImGui::EndTable();
    }
}

void GuiApp::drawPatternsTab() {
    sectionTitle("Where each design pattern shows up", nullptr);
    mutedWrapped("Use this tab during the presentation: each row says what to click to see the pattern working.");
    ImGui::Spacing();

    struct Row {
        const char* pattern;
        const char* classes;
        const char* where;
    };
    static const Row rows[] = {
        {"Factory Method", "MenuCategoryFactory -> MainCourseFactory, SideFactory, DrinkFactory, DessertFactory",
         "Customer > Menu. Each category tab asks its factory to create the dishes from a code."},
        {"Decorator", "MenuItem, AddOnDecorator, FixedPriceAddOn, LargeSize and 12 toppings",
         "Customer > Add... Every add-on wraps the dish once more; the popup shows the decorator chain and the "
         "price updating."},
        {"Strategy", "DeliveryFeeStrategy (3), PaymentStrategy (3), CheckoutService",
         "Customer > Checkout. Swap the delivery rule or payment method and the total changes; checkout code "
         "stays the same. Top up reuses the card strategy and accepts nothing else."},
        {"Composite", "PaymentStrategy (component), SplitPayment (composite), CashOnDelivery, CardPayment, "
                      "WalletPayment (leaves)",
         "Customer > Checkout > Wallet + cash/card. CheckoutService pays the split exactly like one method; "
         "if the card part fails, the wallet part is refunded."},
        {"State", "OrderState, PlacedState ... DeliveredState, CancelledState, Order",
         "Kitchen and Driver buttons call next(). Try Cancel on a PREPARING order: the state refuses."},
        {"Observer", "OrderObserver: CustomerNotifier, KitchenDisplay, DriverDispatcher, SalesReport, GuiLiveFeed",
         "Live feed, Notifications, the Kitchen queue, the Driver list and the Admin numbers all update by "
         "themselves."},
        {"Singleton", "OrderManager::getInstance()",
         "Every tab reads the same orders from the one OrderManager, so all roles agree."},
    };

    if (ImGui::BeginTable("patterns", 3, tableFlags())) {
        ImGui::TableSetupColumn("Pattern", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Classes", ImGuiTableColumnFlags_WidthStretch, 1.0f);
        ImGui::TableSetupColumn("Where to see it", ImGuiTableColumnFlags_WidthStretch, 1.3f);
        ImGui::TableHeadersRow();
        for (const Row& row : rows) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            coloredText(ACCENT, row.pattern);
            ImGui::TableNextColumn();
            mutedWrapped(row.classes);
            ImGui::TableNextColumn();
            wrappedText(row.where);
        }
        ImGui::EndTable();
    }
}

// =============================================================================================
// Popups
// =============================================================================================

void GuiApp::drawCustomizePopup() {
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetFontSize() * 30.0f, 0.0f), ImGuiCond_Always);
    if (!ImGui::BeginPopupModal("Customize item", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings)) {
        return;
    }
    if (customizeSteps_.empty() || !customizeFactory_) {
        ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
        return;
    }
    Customer& customer = *customers_[selectedCustomer_];
    MenuItemPtr current = customizeSteps_.back();

    ImGui::PushFont(nullptr, baseFontSize() * 1.35f);
    text(current->getName());
    ImGui::PopFont();
    wrappedText(current->getDescription());
    ImGui::PushFont(nullptr, baseFontSize() * 1.5f);
    coloredText(ACCENT, money(current->getPrice()));
    ImGui::PopFont();

    ImGui::Spacing();
    coloredText(PATTERN, "Decorator chain (outermost first)");
    std::string chain;
    for (auto it = appliedAddOns_.rbegin(); it != appliedAddOns_.rend(); ++it) {
        chain += getLabel(*it) + "  ->  ";
    }
    chain += customizeSteps_.front()->getName();
    mutedWrapped(chain);

    ImGui::SeparatorText(("Add-ons for " + customizeFactory_->getCategoryName()).c_str());
    std::vector<AddOn> addOns = customizeFactory_->getAddOns();
    float buttonWidth = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
    for (std::size_t i = 0; i < addOns.size(); i++) {
        if (i % 2 == 1) ImGui::SameLine();
        std::string label = getLabel(addOns[i]) + "   " + getPriceText(addOns[i]);
        ImGui::PushID(static_cast<int>(i));
        if (ImGui::Button(label.c_str(), ImVec2(buttonWidth, 0))) {
            customizeSteps_.push_back(applyTo(addOns[i], current));   // wrap in one more decorator
            appliedAddOns_.push_back(addOns[i]);
        }
        ImGui::PopID();
    }
    mutedWrapped("Each click wraps the dish in one more decorator. Click one twice to stack it, e.g. Large Size twice.");

    ImGui::Separator();
    ImGui::BeginDisabled(appliedAddOns_.empty());
    if (ImGui::Button("Undo last add-on")) {
        customizeSteps_.pop_back();
        appliedAddOns_.pop_back();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (colorButton("Add to cart", GREEN_BUTTON)) {
        MenuItemPtr finished = customizeSteps_.back();
        customer.getCart().add(finished);
        setMessage(true, "Added: " + finished->getDescription() + "  " + money(finished->getPrice()));
        ImGui::CloseCurrentPopup();
    }
    ImGui::SameLine();
    if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
}

void GuiApp::drawNewCustomerPopup() {
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetFontSize() * 27.0f, 0.0f), ImGuiCond_Always);
    if (!ImGui::BeginPopupModal("New customer", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings)) {
        return;
    }
    mutedWrapped("Sign up, then start ordering straight away.");
    ImGui::Spacing();

    float labelWidth = ImGui::CalcTextSize("Delivery address").x + ImGui::GetStyle().ItemSpacing.x * 2.0f;
    auto label = [labelWidth](const char* name) {
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(name);
        ImGui::SameLine(labelWidth);
        ImGui::SetNextItemWidth(-FLT_MIN);
    };
    label("Name");
    if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
    ImGui::InputTextWithHint("##name", "up to 20 characters", newName_, sizeof newName_);
    label("Delivery address");
    ImGui::InputTextWithHint("##address", "up to 30 characters", newAddress_, sizeof newAddress_);
    label("Distance (km)");
    ImGui::InputDouble("##distance", &newDistanceKm_, 0.5, 1.0, "%.1f");
    label("Top up now");
    ImGui::InputDouble("##newTopUp", &newTopUp_, 10.0, 100.0, "%.2f");
    if (newTopUp_ > 0) {
        label("Card number");
        ImGui::InputTextWithHint("##newCard", "16 digits, test: 4242 4242 4242 4242", newCard_, sizeof newCard_);
    }
    mutedWrapped("Wallets only get money from a card. Leave the top-up at 0 to skip it.");

    if (!formError_.empty()) {
        ImGui::PushStyleColor(ImGuiCol_Text, BAD);
        wrappedText(formError_);
        ImGui::PopStyleColor();
    }
    ImGui::Spacing();
    if (colorButton("Create account", GREEN_BUTTON) && createCustomer()) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::SameLine();
    if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
}

void GuiApp::drawTopUpPopup() {
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetFontSize() * 25.0f, 0.0f), ImGuiCond_Always);
    if (!ImGui::BeginPopupModal("Top up wallet", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings)) {
        return;
    }
    Customer& customer = *customers_[selectedCustomer_];
    ImGui::PushFont(nullptr, baseFontSize() * 1.25f);
    text(customer.getName() + "'s wallet: " + money(customer.getWalletBalance()));
    ImGui::PopFont();
    ImGui::PushStyleColor(ImGuiCol_Text, PATTERN);
    wrappedText("Card only: WalletTopUpService accepts a CardPayment and nothing else.");
    ImGui::PopStyleColor();
    mutedWrapped("Card payments are simulated. Use a test number such as 4242 4242 4242 4242.");
    ImGui::Spacing();

    float labelWidth = ImGui::CalcTextSize("Card number").x + ImGui::GetStyle().ItemSpacing.x * 2.0f;
    ImGui::AlignTextToFramePadding();
    text("Amount");
    ImGui::SameLine(labelWidth);
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputDouble("##topUpAmount", &topUpAmount_, 10.0, 100.0, "%.2f");
    ImGui::AlignTextToFramePadding();
    text("Card number");
    ImGui::SameLine(labelWidth);
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
    ImGui::InputTextWithHint("##topUpCard", "16 digits", topUpCard_, sizeof topUpCard_);
    mutedText("From " + money(WalletTopUpService::MIN_AMOUNT) + " to " + money(WalletTopUpService::MAX_AMOUNT)
              + " per top-up.");

    if (!topUpError_.empty()) {
        ImGui::PushStyleColor(ImGuiCol_Text, BAD);
        wrappedText(topUpError_);
        ImGui::PopStyleColor();
    }
    ImGui::Spacing();
    if (colorButton("Pay by card and top up", GREEN_BUTTON) && topUpWallet(customer)) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::SameLine();
    if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
}

// =============================================================================================
// Actions
// =============================================================================================

void GuiApp::startCustomizing(const MenuCategoryFactory& factory, const std::string& code) {
    try {
        MenuItemPtr item = factory.orderItem(code);   // Factory Method: the factory picks the class
        customizeFactory_ = &factory;
        customizeSteps_.assign(1, item);
        appliedAddOns_.clear();
        openCustomize_ = true;
    } catch (const std::invalid_argument& e) {
        setMessage(false, e.what());
    }
}

std::shared_ptr<PaymentStrategy> GuiApp::createPayment(Customer& customer, double total) {
    switch (paymentChoice_) {
        case 1: return std::make_shared<CardPayment>(cardNumber_);
        case 2: return std::make_shared<WalletPayment>(customer);
        case 3: {   // Composite: a wallet leaf with a fixed share, plus a cash or card leaf for the rest
            double usable = roundToCents(std::min(customer.getWalletBalance(), total));
            if (usable <= 0) return nullptr;
            auto split = std::make_shared<SplitPayment>();
            split->addPart(std::make_shared<WalletPayment>(customer), std::max(0.01, std::min(walletShare_, usable)));
            if (restChoice_ == 1) {
                split->setRest(std::make_shared<CardPayment>(cardNumber_));
            } else {
                split->setRest(std::make_shared<CashOnDelivery>());
            }
            return split;
        }
        default: return std::make_shared<CashOnDelivery>();
    }
}

void GuiApp::placeOrder(Customer& customer) {
    Cart& cart = customer.getCart();
    if (cart.isEmpty()) {
        setMessage(false, "Your cart is empty. Add something from the menu first.");
        return;
    }
    auto order = std::make_unique<Order>(customer, cart.getItems());
    CheckoutService checkout;
    checkout.setDeliveryFeeStrategy(feeOptions_[static_cast<std::size_t>(feeChoice_)]);
    std::shared_ptr<PaymentStrategy> payment = createPayment(customer, checkout.calculateTotal(*order));
    if (!payment) {
        setMessage(false, "The wallet is empty. Top it up first, or choose another payment method.");
        return;
    }
    checkout.setPaymentStrategy(payment);
    PaymentResult result = checkout.checkout(*order);
    if (!result.isSuccess()) {
        setMessage(false, "Payment failed: " + result.getMessage() + " Choose another method.");
        return;
    }
    Order& placed = manager_.placeOrder(std::move(order));
    cart.clear();
    cardNumber_[0] = '\0';
    setMessage(true, "Order " + orderRef(placed) + " placed. " + result.getMessage());
}

bool GuiApp::createCustomer() {
    std::string name = trimmed(newName_);
    std::string address = trimmed(newAddress_);
    if (name.empty()) {
        formError_ = "Please enter a name.";
    } else if (characterCount(name) > 20) {
        formError_ = "Please keep the name to 20 characters or fewer.";
    } else if (findCustomer(name)) {
        formError_ = "A customer called " + name + " already exists. Please pick another name.";
    } else if (address.empty()) {
        formError_ = "Please enter a delivery address.";
    } else if (characterCount(address) > 30) {
        formError_ = "Please keep the address to 30 characters or fewer.";
    } else if (!(newDistanceKm_ >= 0.1 && newDistanceKm_ <= 50)) {
        formError_ = "Distance must be from 0.1 to 50 km.";
    } else if (!(newTopUp_ == 0 || (newTopUp_ >= WalletTopUpService::MIN_AMOUNT
                                    && newTopUp_ <= WalletTopUpService::MAX_AMOUNT))) {
        formError_ = "The top-up must be 0 (skip) or from " + money(WalletTopUpService::MIN_AMOUNT) + " to "
                     + money(WalletTopUpService::MAX_AMOUNT) + ".";
    } else {
        formError_.clear();
    }
    if (!formError_.empty()) return false;

    std::unique_ptr<Customer> customer;
    try {
        customer = std::make_unique<Customer>(name, address, newDistanceKm_, 0.0);   // wallets start empty
    } catch (const std::invalid_argument& e) {
        formError_ = e.what();
        return false;
    }
    if (newTopUp_ > 0) {   // the first top-up, by card only
        CardPayment card(newCard_);
        PaymentResult result = WalletTopUpService().topUp(*customer, card, newTopUp_);
        if (!result.isSuccess()) {
            formError_ = "Top-up failed: " + result.getMessage();
            return false;   // nothing was charged and no account was created
        }
    }
    customers_.push_back(std::move(customer));
    selectedCustomer_ = customers_.size() - 1;
    setMessage(true, "Welcome, " + name + "! Your account is ready. Wallet: "
                     + money(customers_.back()->getWalletBalance()) + ".");
    return true;
}

bool GuiApp::topUpWallet(Customer& customer) {
    CardPayment card(topUpCard_);   // the only kind of payment WalletTopUpService accepts
    PaymentResult result = WalletTopUpService().topUp(customer, card, topUpAmount_);
    if (!result.isSuccess()) {
        topUpError_ = "Top-up failed: " + result.getMessage();
        return false;
    }
    topUpError_.clear();
    topUpCard_[0] = '\0';
    setMessage(true, result.getMessage());
    return true;
}

void GuiApp::advanceOrder(Order& order) {
    std::string before = order.getStatus();
    try {
        order.next();   // the current state decides what "next" means
        setMessage(true, orderRef(order) + ": " + before + " -> " + order.getStatus());
    } catch (const IllegalTransition& e) {
        setMessage(false, e.what());
    }
}

void GuiApp::cancelOrder(Order& order) {
    try {
        order.cancel();   // the current state decides if this is allowed
        setMessage(true, "Order " + orderRef(order) + " cancelled.");
    } catch (const IllegalTransition& e) {
        setMessage(false, e.what());
    }
}

Customer* GuiApp::findCustomer(const std::string& name) const {
    std::string wanted = lowercase(trimmed(name));
    for (const auto& customer : customers_) {
        if (lowercase(customer->getName()) == wanted) return customer.get();
    }
    return nullptr;
}

void GuiApp::setMessage(bool ok, const std::string& message) {
    messageOk_ = ok;
    message_ = message;
}

}  // namespace gui
}  // namespace quickbite
