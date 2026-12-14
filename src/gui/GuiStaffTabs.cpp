// The staff tabs: Kitchen, Driver, Admin and "How it works".

#define IMGUI_DEFINE_MATH_OPERATORS
#include <algorithm>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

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

// Distance as short text, e.g. 4 -> "4.0".
std::string kmText(double km) {
    char buffer[32];
    std::snprintf(buffer, sizeof buffer, "%.2f", km);
    std::string value = buffer;
    while (value.size() > 1 && value.back() == '0' && value[value.size() - 2] != '.') value.pop_back();
    return value;
}

/** Draws a board column title: icon, title and count. */
void columnHeader(const char* title, Icon iconKind, const ImVec4& color, int count) {
    ui::iconButton((std::string("##column") + title).c_str(), iconKind, 36.0f, ui::withAlpha(color, 0.16f), color);
    ImGui::SameLine(0.0f, 10.0f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 3.0f);
    ui::title(title, 1.1f);
    ImGui::SameLine();
    ui::pill(std::to_string(count), ui::withAlpha(color, 0.16f), color);
}

/** Draws one bar of an Admin chart, with a label and value above it. */
void bar(const std::string& label, const std::string& value, float fraction, const ImVec4& left, const ImVec4& right,
         float width) {
    const Palette& p = Theme::colors();
    float startX = ImGui::GetCursorPosX();
    ui::pushSemibold(0.92f);
    ui::text(label);
    ui::popFont();
    ui::pushBold(0.95f);
    ui::sameLineAt(startX + width - ImGui::CalcTextSize(value.c_str()).x);
    ui::text(value);
    ui::popFont();
    ImVec2 a = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(width, 12.0f));
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(a, ImVec2(a.x + width, a.y + 12.0f), ui::u32(p.surfaceAlt), 6.0f);
    float filled = std::max(12.0f, width * std::min(1.0f, std::max(0.0f, fraction)));
    if (fraction > 0) ui::gradientRect(dl, a, ImVec2(a.x + filled, a.y + 12.0f), left, right, 6.0f);
    ImGui::Dummy(ImVec2(0, 4));
}

}  // namespace

// =============================================================================================
// Kitchen and Driver boards
// =============================================================================================

// Draws one order card. Kitchen cards list the items; driver cards show the address.
void GuiApp::drawTicket(Order& order, bool kitchen, float width) {
    const Palette& p = Theme::colors();
    const Customer& customer = *order.getCustomer();
    ImGui::PushID(order.getId());
    ui::beginCard(width, 14.0f);
    float inner = ui::cardInnerWidth();
    float startX = ImGui::GetCursorPosX();

    // Customer, status and total
    ui::avatar(customer.getName(), 19.0f);
    ImGui::SameLine(0.0f, 10.0f);
    ImGui::BeginGroup();
    ui::pushBold(1.05f);
    ui::text("#" + std::to_string(order.getId()) + "  " + customer.getName());
    ui::popFont();
    ui::statusPill(order.getStatus());
    ImGui::EndGroup();
    ui::pushBold(1.05f);
    std::string total = money(order.getTotal());
    ui::sameLineAt(startX + inner - ImGui::CalcTextSize(total.c_str()).x);
    ui::text(total);
    ui::popFont();
    ImGui::Dummy(ImVec2(0, 2));

    if (kitchen) {
        for (MenuItem* item : order.getItems()) {
            float rowTop = ImGui::GetCursorPosY();
            DishArt::badge(dishCode(item), 32.0f);
            ImGui::SameLine(0.0f, 10.0f);
            ImGui::SetCursorPosY(rowTop + 4.0f);
            ui::pushSemibold(0.9f);
            ui::textWrapped(item->getDescription());
            ui::popFont();
        }
    } else {
        ui::icon(Icon::Pin, 18.0f, p.accent);
        ImGui::SameLine(0.0f, 6.0f);
        ui::pushSemibold(0.95f);
        ui::textWrapped(customer.getAddress());
        ui::popFont();
        ui::pill(kmText(customer.getDistanceKm()) + " km", ui::withAlpha(p.info, 0.14f), p.info);
        ImGui::SameLine();
        ui::pill("Pay: " + order.getPaymentMethod(), ui::withAlpha(p.teal, 0.14f), p.teal);
    }
    ImGui::Dummy(ImVec2(0, 2));

    // State: the button text depends on the current status
    const char* next = nullptr;
    std::string status = order.getStatus();
    if (status == "PLACED") next = "Start preparing##next";
    else if (status == "PREPARING") next = "Mark ready##next";
    else if (status == "READY_FOR_PICKUP") next = "Pick up##next";
    else if (status == "OUT_FOR_DELIVERY") next = "Mark delivered##next";
    if (kitchen) {
        // Kitchen: next step and Cancel
        float cancelWidth = 96.0f;
        if (next && ui::primaryButton(next, ImVec2(inner - cancelWidth - ImGui::GetStyle().ItemSpacing.x, 42.0f))) {
            advanceOrder(order);
        }
        ImGui::SameLine();
        if (ui::softButton("Cancel##cancel", p.danger, ImVec2(cancelWidth, 42.0f))) cancelOrder(order);
    } else if (next && ui::primaryButton(next, ImVec2(inner, 42.0f))) {
        advanceOrder(order);
    }
    ui::endCard();
    ImGui::Dummy(ImVec2(0, 4));
    ImGui::PopID();
}

// Draws the Kitchen board: new orders and orders being prepared (Observer + State).
void GuiApp::drawKitchenTab() {
    const Palette& p = Theme::colors();
    ui::sectionHeader("Kitchen board", "Observer: KitchenDisplay  +  State");
    ui::textMutedWrapped("New orders appear here by themselves: the KitchenDisplay observer keeps this list. The "
                         "buttons call order.next() and order.cancel(), and the order's current state decides what "
                         "happens. Try Cancel on an order that is already being prepared.");
    ImGui::Dummy(ImVec2(0, 6));

    std::vector<Order*> fresh;
    std::vector<Order*> cooking;
    // Split the kitchen queue into two columns
    for (Order* order : manager_->getKitchenDisplay()->getQueue()) {
        (order->getStatus() == "PLACED" ? fresh : cooking).push_back(order);
    }
    const float spacing = 18.0f;
    float columnWidth = (ImGui::GetContentRegionAvail().x - spacing) * 0.5f;

    ImGui::BeginGroup();
    columnHeader("New orders", Icon::Bell, p.info, static_cast<int>(fresh.size()));
    for (Order* order : fresh) drawTicket(*order, true, columnWidth);
    if (fresh.empty()) {
        ui::beginCard(columnWidth, 16.0f, &p.surfaceAlt);
        ui::emptyState(Icon::Check, "All caught up", "New orders will pop in here.");
        ui::endCard();
    }
    ImGui::EndGroup();
    ImGui::SameLine(0.0f, spacing);
    ImGui::BeginGroup();
    columnHeader("Preparing", Icon::Kitchen, p.warning, static_cast<int>(cooking.size()));
    for (Order* order : cooking) drawTicket(*order, true, columnWidth);
    if (cooking.empty()) {
        ui::beginCard(columnWidth, 16.0f, &p.surfaceAlt);
        ui::emptyState(Icon::Kitchen, "Nothing on the stove", "Start preparing a new order.");
        ui::endCard();
    }
    ImGui::EndGroup();
}

// Draws the Driver board: orders ready for pickup and orders on the way (Observer + State).
void GuiApp::drawDriverTab() {
    const Palette& p = Theme::colors();
    ui::sectionHeader("Delivery board", "Observer: DriverDispatcher  +  State");
    ui::textMutedWrapped("Orders appear here once the kitchen marks them ready, and leave when they are delivered. "
                         "The DriverDispatcher observer keeps this list.");
    ImGui::Dummy(ImVec2(0, 6));

    std::vector<Order*> ready;
    std::vector<Order*> onTheWay;
    // Split the pickups into two columns
    for (Order* order : manager_->getDriverDispatcher()->getPickups()) {
        (order->getStatus() == "READY_FOR_PICKUP" ? ready : onTheWay).push_back(order);
    }
    const float spacing = 18.0f;
    float columnWidth = (ImGui::GetContentRegionAvail().x - spacing) * 0.5f;

    ImGui::BeginGroup();
    columnHeader("Ready for pickup", Icon::Bag, p.teal, static_cast<int>(ready.size()));
    for (Order* order : ready) drawTicket(*order, false, columnWidth);
    if (ready.empty()) {
        ui::beginCard(columnWidth, 16.0f, &p.surfaceAlt);
        ui::emptyState(Icon::Clock, "Nothing to pick up", "Waiting for the kitchen.");
        ui::endCard();
    }
    ImGui::EndGroup();
    ImGui::SameLine(0.0f, spacing);
    ImGui::BeginGroup();
    columnHeader("On the way", Icon::Scooter, p.purple, static_cast<int>(onTheWay.size()));
    for (Order* order : onTheWay) drawTicket(*order, false, columnWidth);
    if (onTheWay.empty()) {
        ui::beginCard(columnWidth, 16.0f, &p.surfaceAlt);
        ui::emptyState(Icon::Scooter, "No deliveries running", "Pick up an order to start.");
        ui::endCard();
    }
    ImGui::EndGroup();
}

// =============================================================================================
// Admin dashboard
// =============================================================================================

// Draws the Admin dashboard: stat cards, two charts and a table of all orders.
void GuiApp::drawAdminTab() {
    const Palette& p = Theme::colors();
    const SalesReport& report = *manager_->getSalesReport();
    std::vector<Order*> orders = manager_->getAllOrders();
    ui::sectionHeader("Today at QuickBite", "Singleton: OrderManager  +  Observer: SalesReport");
    ImGui::Dummy(ImVec2(0, 2));

    // Stat cards in one row
    struct Stat {
        const char* label;
        std::string value;
        Icon icon;
        ImVec4 color;
    };
    const Stat stats[] = {
        {"Orders", std::to_string(orders.size()), Icon::Bag, p.primary},
        {"Active", std::to_string(manager_->countActive()), Icon::Clock, p.warning},
        {"Delivered", std::to_string(report.getDeliveredCount()), Icon::Check, p.success},
        {"Cancelled", std::to_string(report.getCancelledCount()), Icon::Cross, p.danger},
        {"Revenue", money(report.getRevenue()), Icon::Wallet, p.purple},
    };
    const float spacing = 14.0f;
    float cardWidth = (ImGui::GetContentRegionAvail().x - spacing * 4.0f) / 5.0f;
    for (int i = 0; i < 5; i++) {
        if (i > 0) ImGui::SameLine(0.0f, spacing);
        ui::beginCard(cardWidth, 14.0f);
        ui::iconButton((std::string("##stat") + stats[i].label).c_str(), stats[i].icon, 38.0f,
                       ui::withAlpha(stats[i].color, 0.15f), stats[i].color);
        ui::pushBold(1.6f);
        ui::textColored(stats[i].color, stats[i].value);
        ui::popFont();
        ui::textMuted(stats[i].label);
        ui::endCard();
    }
    ImGui::Dummy(ImVec2(0, 6));

    // Two charts side by side
    float half = (ImGui::GetContentRegionAvail().x - spacing) * 0.5f;
    ui::beginCard(half, 16.0f);
    ui::title("Revenue by payment", 1.05f);
    ui::textMuted("Delivered orders only");
    ImGui::Dummy(ImVec2(0, 2));
    {
        // Chart 1: revenue by payment method
        const auto byPayment = report.getRevenueByPayment();
        double best = 0;
        for (const auto& entry : byPayment) best = std::max(best, entry.second);
        if (byPayment.empty()) ui::textMuted("No delivered orders yet.");
        for (const auto& entry : byPayment) {
            bar(entry.first, money(entry.second), static_cast<float>(entry.second / best), p.primary, p.accent,
                ui::cardInnerWidth());
        }
    }
    ui::endCard(190.0f);
    ImGui::SameLine(0.0f, spacing);
    ui::beginCard(half, 16.0f);
    ui::title("Orders by status", 1.05f);
    ui::textMuted("Every order in the system");
    ImGui::Dummy(ImVec2(0, 2));
    {
        // Chart 2: count orders in each status
        const char* const statuses[] = {"PLACED", "PREPARING", "READY_FOR_PICKUP", "OUT_FOR_DELIVERY", "DELIVERED", "CANCELLED"};
        int counts[6] = {0, 0, 0, 0, 0, 0};
        int most = 1;
        for (const Order* order : orders) {
            for (int i = 0; i < 6; i++) {
                if (order->getStatus() == statuses[i]) counts[i]++;
            }
        }
        for (int count : counts) most = std::max(most, count);
        for (int i = 0; i < 6; i++) {
            if (counts[i] == 0) continue;
            ImVec4 c = ui::statusColor(statuses[i]);
            bar(ui::statusLabel(statuses[i]), std::to_string(counts[i]), static_cast<float>(counts[i]) / static_cast<float>(most),
                c, ui::mix(c, WHITE, 0.25f), ui::cardInnerWidth());
        }
    }
    ui::endCard(190.0f);
    ImGui::Dummy(ImVec2(0, 6));

    ui::beginCard();
    ui::title("All orders", 1.05f);
    ImGui::Dummy(ImVec2(0, 2));
    // Table of all orders, one row each
    ImGuiTableFlags flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_SizingStretchProp
                            | ImGuiTableFlags_PadOuterX;
    if (ImGui::BeginTable("allOrders", 7, flags, ImVec2(ui::cardInnerWidth(), 0))) {
        ImGui::TableSetupColumn("Order", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Customer", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Subtotal", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Delivery", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Total", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Payment", ImGuiTableColumnFlags_WidthStretch);
        ui::pushSemibold(0.88f);
        ImGui::TableHeadersRow();
        ui::popFont();
        for (const Order* order : orders) {
            ImGui::TableNextRow(0, 34.0f);
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ui::pushBold(0.95f);
            ui::text("#" + std::to_string(order->getId()));
            ui::popFont();
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ui::text(order->getCustomer()->getName());
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ui::statusPill(order->getStatus());
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ui::textRight(money(order->getSubtotal()));
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ui::textRight(money(order->getDeliveryFee()));
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ui::pushBold(0.95f);
            ui::textRight(money(order->getTotal()));
            ui::popFont();
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ui::textMuted(order->getPaymentMethod());
        }
        ImGui::EndTable();
    }
    ui::endCard();
    ImGui::Dummy(ImVec2(0, 6));
}

// =============================================================================================
// How it works
// =============================================================================================

// Draws the "How it works" tab: one card per design pattern with where to try it.
void GuiApp::drawPatternsTab() {
    const Palette& p = Theme::colors();
    ui::sectionHeader("Seven patterns, one app", nullptr);
    ui::textMutedWrapped("Use this tab during the presentation: each card says where to click to see the pattern working.");
    ImGui::Dummy(ImVec2(0, 4));

    // Name, type, classes and where to see it in the app
    struct PatternCard {
        const char* name;
        const char* kind;
        const char* classes;
        const char* tryIt;
        ImVec4 color;
        Icon icon;
    };
    const PatternCard cards[] = {
        {"Factory Method", "Creational", "MenuFactory -> MainCourseFactory, SideFactory, DrinkFactory, DessertFactory",
         "Customer tab: each category chip asks its factory to create the dishes.", p.primary, Icon::Kitchen},
        {"Singleton", "Creational", "OrderManager::getInstance()",
         "Every tab reads the same orders from the one OrderManager, so all roles agree.", p.info, Icon::Sparkle},
        {"Decorator", "Structural", "MenuItem, ToppingDecorator, 12 toppings and LargeSize",
         "Tap + on a dish: every topping wraps it once more, and the dialog shows the chain and the price.", p.accent,
         Icon::Plus},
        {"Composite", "Structural", "PaymentStrategy, SplitPayment (composite), CashPayment, CardPayment, WalletPayment",
         "Checkout > Wallet + cash/card. If the card part fails, the wallet part is refunded.", p.purple, Icon::Split},
        {"Strategy", "Behavioural", "DeliveryFeeStrategy (3 rules), PaymentStrategy (3 methods), Checkout",
         "Checkout: switch the delivery rule or payment method; the total changes, the checkout code doesn't.", p.teal,
         Icon::Card},
        {"State", "Behavioural", "OrderState, PlacedState ... DeliveredState, CancelledState, Order",
         "Kitchen and Driver buttons call next(). Cancel a preparing order: its state refuses.", p.warning, Icon::Clock},
        {"Observer", "Behavioural", "OrderObserver: CustomerNotifier, KitchenDisplay, DriverDispatcher, SalesReport, GuiLiveFeed",
         "Live feed, notifications, both boards and the Admin numbers all update by themselves.", p.success, Icon::Bell},
    };
    const float spacing = 16.0f;
    float cardWidth = (ImGui::GetContentRegionAvail().x - spacing) * 0.5f;
    // Two cards per row
    for (int i = 0; i < 7; i++) {
        if (i % 2 == 1) ImGui::SameLine(0.0f, spacing);
        const PatternCard& card = cards[i];
        ImGui::PushID(i);
        ui::beginCard(cardWidth, 16.0f);
        ui::iconButton("##patternIcon", card.icon, 40.0f, ui::withAlpha(card.color, 0.16f), card.color);
        ImGui::SameLine(0.0f, 12.0f);
        ImGui::BeginGroup();
        ui::pushBold(1.15f);
        ui::textColored(card.color, card.name);
        ui::popFont();
        ui::pill(card.kind, ui::withAlpha(p.textMuted, 0.14f), p.textMuted);
        ImGui::EndGroup();
        ImGui::Dummy(ImVec2(0, 2));
        ui::pushRegular(0.86f);
        ui::textMutedWrapped(card.classes);
        ui::popFont();
        ui::pushSemibold(0.95f);
        ui::textWrapped(card.tryIt);
        ui::popFont();
        ui::endCard(150.0f);
        ImGui::PopID();
    }
}

}  // namespace gui
}  // namespace quickbite
