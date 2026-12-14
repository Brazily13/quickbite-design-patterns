#define IMGUI_DEFINE_MATH_OPERATORS
#include "gui/GuiApp.h"

#include <algorithm>
#include <cctype>
#include <cfloat>
#include <cmath>
#include <stdexcept>
#include <utility>

#include "imgui.h"

#include "gui/DishArt.h"
#include "gui/Theme.h"
#include "gui/Widgets.h"
#include "patterns/Composite.h"
#include "patterns/Decorator.h"
#include "patterns/SeedData.h"
#include "util/Format.h"

namespace quickbite {
namespace gui {

using ui::Icon;

namespace {

// Small helpers used only in this file.
const ImVec4 WHITE(1, 1, 1, 1);

// Order number as text, e.g. "#3".
std::string orderRef(const Order& order) {
    return "#" + std::to_string(order.getId());
}

int characterCount(const std::string& value) {   // counts letters, not bytes (UTF-8)
    int count = 0;
    for (unsigned char c : value) {
        if ((c & 0xC0) != 0x80) count++;
    }
    return count;
}

// Returns the text in lower case.
std::string lowercase(std::string value) {
    for (char& c : value) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return value;
}

/** Draws a label on the left of an input. All inputs line up at `labelWidth`. */
void formLabel(const char* label, float labelWidth) {
    ImGui::AlignTextToFramePadding();
    ui::pushSemibold(0.92f);
    ImGui::TextUnformatted(label);
    ui::popFont();
    ImGui::SameLine(labelWidth);
    ImGui::SetNextItemWidth(-FLT_MIN);
}

/** Draws a dialog's title with a close button. Returns true if the close button was clicked. */
bool dialogTitle(const std::string& title, Icon iconKind) {
    const Palette& p = Theme::colors();
    ImVec2 start = ImGui::GetCursorPos();
    float width = ImGui::GetContentRegionAvail().x;
    ui::iconButton("##dialogIcon", iconKind, 40.0f, ui::withAlpha(p.primary, 0.14f), p.primary);
    ImGui::SameLine();
    ImGui::SetCursorPosY(start.y + 4.0f);
    ui::title(title, 1.35f);
    ImGui::SetCursorPos(ImVec2(start.x + width - 32.0f, start.y + 4.0f));
    bool closed = ui::iconButton("##dialogClose", Icon::Cross, 32.0f, p.surfaceAlt, p.textMuted);
    ImGui::SetCursorPos(ImVec2(start.x, start.y + 52.0f));
    return closed;
}

}  // namespace

// =============================================================================================
// Setup
// =============================================================================================

// Singleton: get the one OrderManager. Then build the menu, fee options and customers.
GuiApp::GuiApp() : manager_(OrderManager::getInstance()) {
    // Factory Method: one factory per menu category
    menu_.push_back(new MainCourseFactory());
    menu_.push_back(new SideFactory());
    menu_.push_back(new DrinkFactory());
    menu_.push_back(new DessertFactory());
    // Remember each dish's code so we can show its picture
    for (MenuFactory* factory : menu_) {
        for (const std::string& code : factory->getItemCodes()) {
            MenuItem* dish = factory->orderItem(code);
            dishCodes_[dish->getName()] = code;
            delete dish;
        }
    }

    // Strategy: the delivery fee choices
    feeOptions_.push_back(new FlatFee(20.00));
    feeOptions_.push_back(new DistanceFee(5.00, 10.00));
    feeOptions_.push_back(new FreeDeliveryOver(300.00, 25.00));

    loadSeedData(customers_);
    manager_->addObserverToAllOrders(&liveFeed_);   // Observer: the live feed hears every status change
}

// Loads fonts and the light theme.
void GuiApp::setUpStyle() {
    Theme::loadFonts();
    Theme::applySizes();
    Theme::applyColors(false);
}

// =============================================================================================
// Frame
// =============================================================================================

// Draws one frame: header, tabs, tab content, live feed, dialogs and pop-ups.
void GuiApp::drawFrame() {
    const Palette& p = Theme::colors();
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings
                             | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollWithMouse;
    // One full-screen window with no title bar
    ImGui::Begin("QuickBite", nullptr, flags);

    drawHeader();
    drawNavigation();

    // Left: the active tab's content
    const ImGuiStyle& style = ImGui::GetStyle();
    float feedWidth = std::max(260.0f, ImGui::GetFontSize() * 16.5f);
    ImVec2 available = ImGui::GetContentRegionAvail();

    ImGuiWindowFlags contentFlags =
        activeTab_ == CUSTOMER_TAB ? ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse : 0;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6, 6));
    ImGui::BeginChild("content", ImVec2(available.x - feedWidth - style.ItemSpacing.x, available.y),
                      ImGuiChildFlags_AlwaysUseWindowPadding, contentFlags);
    ImGui::PopStyleVar();
    switch (activeTab_) {
        case KITCHEN_TAB:  drawKitchenTab(); break;
        case DRIVER_TAB:   drawDriverTab(); break;
        case ADMIN_TAB:    drawAdminTab(); break;
        case PATTERNS_TAB: drawPatternsTab(); break;
        default:           drawCustomerTab(); break;
    }
    ImGui::EndChild();

    ImGui::SameLine();
    // Right: the live feed panel
    ImVec2 feedMin = ImGui::GetCursorScreenPos();
    feedMin.y += 6.0f;
    ImGui::SetCursorScreenPos(feedMin);
    ImVec2 feedSize(feedWidth, available.y - 12.0f);
    ui::panelShadow(feedMin, feedMin + feedSize, style.ChildRounding);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, p.surface);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16, 14));
    ImGui::BeginChild("feed", feedSize, ImGuiChildFlags_AlwaysUseWindowPadding);
    drawLiveFeed();
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();

    // Dialogs open here, at window level, so they work from any tab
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

    // Pop-up messages on top of everything
    drawToasts();
    ImGui::End();
}

// Draws the colourful header bar with logo, title, stats and theme switch.
void GuiApp::drawHeader() {
    const Palette& p = Theme::colors();
    float width = ImGui::GetContentRegionAvail().x;
    float height = 88.0f;
    ImVec2 a = ImGui::GetCursorScreenPos();
    ImVec2 b(a.x + width, a.y + height);
    ImDrawList* dl = ImGui::GetWindowDrawList();

    // Gradient background
    ui::panelShadow(a, b, 22.0f);
    ui::gradientRect(dl, a, b, p.primary, p.accent, 22.0f);
    dl->PushClipRect(a, b, true);   // decorative bubbles
    dl->AddCircleFilled(ImVec2(b.x - 150.0f, a.y + 6.0f), 64.0f, ui::u32(WHITE, 0.10f));
    dl->AddCircleFilled(ImVec2(b.x - 30.0f, b.y - 4.0f), 52.0f, ui::u32(WHITE, 0.12f));
    dl->AddCircleFilled(ImVec2(a.x + width * 0.52f, b.y + 26.0f), 58.0f, ui::u32(WHITE, 0.07f));
    dl->AddCircleFilled(ImVec2(a.x + width * 0.38f, a.y - 10.0f), 30.0f, ui::u32(WHITE, 0.08f));
    dl->PopClipRect();

    // Logo
    ImVec2 logo(a.x + 48.0f, a.y + height * 0.5f);
    dl->AddCircleFilled(logo, 29.0f, ui::u32(WHITE));
    ui::drawIcon(dl, Icon::Bag, ImVec2(logo.x, logo.y - 1.0f), 34.0f, ui::u32(p.primary));
    ui::drawIcon(dl, Icon::Sparkle, ImVec2(logo.x + 13.0f, logo.y - 15.0f), 14.0f, ui::u32(p.accent));

    // Title and subtitle
    ui::pushBold(1.85f);
    dl->AddText(ImVec2(a.x + 90.0f, a.y + 12.0f), ui::u32(WHITE), "QuickBite");
    ui::popFont();
    ui::pushSemibold(0.86f);
    dl->AddText(ImVec2(a.x + 92.0f, a.y + 54.0f), ui::u32(WHITE, 0.88f),
                "Food ordering & delivery  \xC2\xB7  7 design patterns in C++");
    ui::popFont();

    // Light/dark switch and stat chips on the right
    ImGui::Dummy(ImVec2(width, height));
    ImVec2 after = ImGui::GetCursorScreenPos();
    float x = b.x - 22.0f - 42.0f;
    ImGui::SetCursorScreenPos(ImVec2(x, a.y + (height - 42.0f) * 0.5f));
    if (ui::iconButton("##theme", darkMode_ ? Icon::Sun : Icon::Moon, 42.0f, ui::withAlpha(WHITE, 0.22f), WHITE)) {
        darkMode_ = !darkMode_;
        Theme::applyColors(darkMode_);
    }
    if (ImGui::IsItemHovered()) ImGui::SetTooltip(darkMode_ ? "Light mode" : "Dark mode");

    // Stat chips, placed right to left
    const std::string stats[] = {std::to_string(customers_.size()) + " customers",
                                 std::to_string(manager_->countActive()) + " active",
                                 std::to_string(manager_->getAllOrders().size()) + " orders"};
    ui::pushSemibold(0.9f);
    x -= 12.0f;
    for (const std::string& stat : stats) {
        ImVec2 ts = ImGui::CalcTextSize(stat.c_str());
        float w = ts.x + 28.0f;
        x -= w;
        ImVec2 chipMin(x, a.y + height * 0.5f - 17.0f);
        dl->AddRectFilled(chipMin, ImVec2(x + w, chipMin.y + 34.0f), ui::u32(WHITE, 0.20f), 17.0f);
        dl->AddText(ImVec2(x + 14.0f, chipMin.y + (34.0f - ts.y) * 0.5f), ui::u32(WHITE), stat.c_str());
        x -= 8.0f;
    }
    ui::popFont();
    ImGui::SetCursorScreenPos(ImVec2(after.x, after.y + 4.0f));
    ImGui::Dummy(ImVec2(0, 0));
}

// Draws the tab buttons. Kitchen and Driver show how many orders wait.
void GuiApp::drawNavigation() {
    const Palette& p = Theme::colors();
    struct NavItem {
        const char* label;
        Icon icon;
        int badge;
    };
    const NavItem items[] = {
        {"Customer##nav", Icon::User, 0},
        {"Kitchen##nav", Icon::Kitchen, static_cast<int>(manager_->getKitchenDisplay()->getQueue().size())},
        {"Driver##nav", Icon::Scooter, static_cast<int>(manager_->getDriverDispatcher()->getPickups().size())},
        {"Admin##nav", Icon::Chart, 0},
        {"How it works##nav", Icon::Bulb, 0},
    };
    for (int i = 0; i < 5; i++) {
        if (i > 0) ImGui::SameLine(0.0f, 10.0f);
        if (ui::chip(items[i].label, activeTab_ == i, items[i].icon)) {
            activeTab_ = i;
        }
        if (items[i].badge > 0) {
            ImVec2 corner(ImGui::GetItemRectMax().x - 4.0f, ImGui::GetItemRectMin().y + 3.0f);
            ui::countBubble(corner, items[i].badge, p.accent);
        }
    }
    ImGui::Dummy(ImVec2(0, 2));
}

// Draws the live feed panel (Observer): one line per order, newest first.
void GuiApp::drawLiveFeed() {
    const Palette& p = Theme::colors();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    // Title with a pulsing "live" dot
    ImVec2 a = ImGui::GetCursorScreenPos();
    float pulse = 0.5f + 0.5f * std::sin(static_cast<float>(ImGui::GetTime()) * 3.0f);
    ImVec2 dot(a.x + 8.0f, a.y + 15.0f);
    dl->AddCircleFilled(dot, 6.0f + 5.0f * pulse, ui::u32(p.danger, 0.25f * (1.0f - pulse)));
    dl->AddCircleFilled(dot, 6.0f, ui::u32(p.danger));
    ImGui::Dummy(ImVec2(18, 0));
    ImGui::SameLine();
    ui::title("Live feed", 1.25f);
    ui::patternTag("Observer: GuiLiveFeed");
    ui::textMutedWrapped("The latest status of each order. When an order changes, its line updates and jumps to the top.");
    ImGui::Dummy(ImVec2(0, 6));

    // Order lines, joined by a timeline
    const std::vector<GuiLiveFeed::Entry>& entries = liveFeed_.getEntries();
    if (entries.empty()) {
        ui::emptyState(Icon::Bell, "All quiet", "Place an order to see it here.");
        return;
    }
    bool first = true;
    float previousDotY = 0.0f;
    for (auto it = entries.rbegin(); it != entries.rend(); ++it) {   // newest first
        ImVec2 row = ImGui::GetCursorScreenPos();
        ImVec2 center(row.x + 9.0f, row.y + 12.0f);
        ImVec4 color = ui::statusColor(it->status);
        if (!first) {
            dl->AddLine(ImVec2(center.x, previousDotY + 10.0f), ImVec2(center.x, center.y - 10.0f), ui::u32(p.border), 2.0f);
        }
        dl->AddCircleFilled(center, 8.0f, ui::u32(color, 0.22f));
        dl->AddCircleFilled(center, 4.5f, ui::u32(color));

        ImGui::Indent(28.0f);
        ui::pushSemibold(0.95f);
        ImGui::TextUnformatted(("#" + std::to_string(it->orderId) + "  " + it->customer).c_str());
        ui::popFont();
        ui::statusPill(it->status);
        ImGui::SameLine();
        ui::pushRegular(0.8f);
        ui::textMuted(it->time);
        ui::popFont();
        ImGui::Unindent(28.0f);
        ImGui::Dummy(ImVec2(0, 6));
        previousDotY = center.y;
        first = false;
    }
}

// Draws the pop-up messages. Each one slides in and fades out after 5 seconds.
void GuiApp::drawToasts() {
    const Palette& p = Theme::colors();
    const double lifetime = 5.0;
    double now = ImGui::GetTime();
    toasts_.erase(std::remove_if(toasts_.begin(), toasts_.end(),
                                 [&](const Toast& toast) { return now - toast.shownAt > lifetime; }),
                  toasts_.end());
    if (toasts_.empty()) return;

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImFont* font = Theme::fonts().semibold;
    float fontSize = Theme::baseSize() * 0.95f * ImGui::GetStyle().FontScaleDpi;
    float right = viewport->WorkPos.x + viewport->WorkSize.x - 24.0f;
    float bottom = viewport->WorkPos.y + viewport->WorkSize.y - 24.0f;
    const float maxWidth = 470.0f;

    for (auto it = toasts_.rbegin(); it != toasts_.rend(); ++it) {   // newest at the bottom
        // Fade and slide in by age
        float age = static_cast<float>(now - it->shownAt);
        float alpha = std::min(1.0f, age / 0.2f) * std::min(1.0f, static_cast<float>(lifetime - age) / 0.6f);
        float slide = (1.0f - std::min(1.0f, age / 0.25f)) * 40.0f;
        ImVec2 textSize = font->CalcTextSizeA(fontSize, FLT_MAX, maxWidth - 76.0f, it->text.c_str());
        float w = std::min(maxWidth, textSize.x + 82.0f);
        float h = std::max(58.0f, textSize.y + 30.0f);
        ImVec2 min(right - w + slide, bottom - h);
        ImVec2 max(right + slide, bottom);
        ImVec4 accent = it->ok ? p.success : p.danger;

        // Shadow, card, coloured edge, icon and text
        for (int i = 3; i >= 1; i--) {
            float grow = static_cast<float>(i) * 3.0f;
            dl->AddRectFilled(ImVec2(min.x - grow * 0.4f, min.y + grow * 0.5f), ImVec2(max.x + grow * 0.4f, max.y + grow * 1.3f),
                              ui::u32(p.shadow, alpha * 0.8f / static_cast<float>(i)), 16.0f + grow);
        }
        dl->AddRectFilled(min, max, ui::u32(p.surface, alpha), 16.0f);
        dl->AddRectFilled(min, ImVec2(min.x + 6.0f, max.y), ui::u32(accent, alpha), 16.0f, ImDrawFlags_RoundCornersLeft);
        ImVec2 badge(min.x + 34.0f, min.y + h * 0.5f);
        dl->AddCircleFilled(badge, 15.0f, ui::u32(accent, alpha));
        ui::drawIcon(dl, it->ok ? Icon::Check : Icon::Cross, badge, 18.0f, ui::u32(WHITE, alpha));
        dl->AddText(font, fontSize, ImVec2(min.x + 60.0f, min.y + (h - textSize.y) * 0.5f), ui::u32(p.text, alpha),
                    it->text.c_str(), nullptr, maxWidth - 76.0f);
        bottom -= h + 12.0f;
    }
}

// =============================================================================================
// Dialogs
// =============================================================================================

// Decorator dialog: add toppings to a dish, then add it to the cart.
void GuiApp::drawCustomizePopup() {
    const Palette& p = Theme::colors();
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(600.0f, 0.0f), ImGuiCond_Always);
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 20.0f);   // dialogs use window rounding
    bool open = ImGui::BeginPopupModal("Customize item", nullptr, flags);
    ImGui::PopStyleVar();
    if (!open) return;
    if (!customized_ || !customizeFactory_) {
        ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
        return;
    }
    Customer& customer = *customers_[selectedCustomer_];
    MenuItem* current = customized_;

    if (dialogTitle("Make it yours", Icon::Sparkle)) ImGui::CloseCurrentPopup();

    // Dish picture, name and price
    DishArt::badge(customizeCode_, 120.0f);
    ImGui::SameLine(0.0f, 18.0f);
    ImGui::BeginGroup();
    ui::title(current->getName(), 1.3f);
    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 400.0f);
    ui::textMutedWrapped(current->getDescription());
    ImGui::PopTextWrapPos();
    ui::pushBold(1.7f);
    ui::textColored(p.primary, money(current->getPrice()));
    ui::popFont();
    ImGui::EndGroup();

    ImGui::Dummy(ImVec2(0, 4));
    // The chain of toppings around the dish
    ui::patternTag("Decorator chain, outermost first");
    std::string chain;
    for (auto it = appliedToppings_.rbegin(); it != appliedToppings_.rend(); ++it) {
        chain += *it + "  \xC2\xBB  ";
    }
    chain += current->getName();
    ui::pushSemibold(0.92f);
    ui::textWrapped(chain);
    ui::popFont();

    ImGui::Dummy(ImVec2(0, 6));
    // One button per topping
    ui::title("Add-ons for " + customizeFactory_->getCategoryName(), 1.0f);
    std::vector<std::string> toppings = customizeFactory_->getToppings();
    float buttonWidth = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
    for (std::size_t i = 0; i < toppings.size(); i++) {
        if (i % 2 == 1) ImGui::SameLine();
        std::string label = "+ " + toppings[i] + "   " + ToppingFactory::getPriceText(toppings[i]) + "##addon"
                            + std::to_string(i);
        if (ui::softButton(label.c_str(), p.primary, ImVec2(buttonWidth, ImGui::GetFrameHeight() + 6.0f))) {
            customized_ = ToppingFactory::addTopping(toppings[i], customized_);   // wrap in one more decorator
            appliedToppings_.push_back(toppings[i]);
        }
    }
    ui::textMutedWrapped("Every tap wraps the dish in one more decorator. Tap one twice to stack it.");

    ImGui::Dummy(ImVec2(0, 6));
    // Undo and add to cart
    ImGui::BeginDisabled(appliedToppings_.empty());
    if (ui::softButton("Undo##customize", p.textMuted, ImVec2(110.0f, 46.0f))) {
        appliedToppings_.pop_back();
        rebuildCustomized();   // rebuild without the last topping
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    std::string addLabel = "Add to cart  \xC2\xB7  " + money(customized_->getPrice()) + "##addToCart";
    if (ui::primaryButton(addLabel.c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 46.0f))) {
        MenuItem* finished = customized_;
        customized_ = nullptr;   // the cart owns it now
        customer.addToCart(finished);
        notify(true, "Added " + finished->getDescription() + " (" + money(finished->getPrice()) + ")");
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
}

// Dialog to sign up a new customer.
void GuiApp::drawNewCustomerPopup() {
    const Palette& p = Theme::colors();
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(520.0f, 0.0f), ImGuiCond_Always);
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 20.0f);   // dialogs use window rounding
    bool open = ImGui::BeginPopupModal("New customer", nullptr, flags);
    ImGui::PopStyleVar();
    if (!open) return;
    if (dialogTitle("Join QuickBite", Icon::User)) ImGui::CloseCurrentPopup();
    ui::textMutedWrapped("Sign up, then start ordering straight away.");
    ImGui::Dummy(ImVec2(0, 4));

    // Form fields
    float labelWidth = ImGui::CalcTextSize("Delivery address").x + 34.0f;
    formLabel("Name", labelWidth);
    if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
    ImGui::InputTextWithHint("##name", "up to 20 characters", newName_, sizeof newName_);
    formLabel("Delivery address", labelWidth);
    ImGui::InputTextWithHint("##address", "up to 30 characters", newAddress_, sizeof newAddress_);
    formLabel("Distance (km)", labelWidth);
    ImGui::InputDouble("##distance", &newDistanceKm_, 0.5, 1.0, "%.1f");
    formLabel("Top up now", labelWidth);
    ImGui::InputDouble("##newTopUp", &newTopUp_, 10.0, 100.0, "%.2f");
    if (newTopUp_ > 0) {
        formLabel("Card number", labelWidth);
        ImGui::InputTextWithHint("##newCard", "16 digits, test: 4242 4242 4242 4242", newCard_, sizeof newCard_);
    }
    ui::textMutedWrapped("Wallets only get money from a card. Leave the top-up at 0 to skip it.");

    // Error message, if any
    if (!formError_.empty()) {
        ui::icon(Icon::Cross, 18.0f, p.danger);
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, p.danger);
        ui::textWrapped(formError_);
        ImGui::PopStyleColor();
    }
    ImGui::Dummy(ImVec2(0, 4));
    if (ui::primaryButton("Create account##create", ImVec2(-1.0f, 46.0f)) && createCustomer()) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
}

// Dialog to add money to the wallet by card.
void GuiApp::drawTopUpPopup() {
    const Palette& p = Theme::colors();
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(500.0f, 0.0f), ImGuiCond_Always);
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 20.0f);   // dialogs use window rounding
    bool open = ImGui::BeginPopupModal("Top up wallet", nullptr, flags);
    ImGui::PopStyleVar();
    if (!open) return;
    Customer& customer = *customers_[selectedCustomer_];
    if (dialogTitle("Top up wallet", Icon::Wallet)) ImGui::CloseCurrentPopup();

    // Current balance
    ui::beginCard(0.0f, 14.0f, &p.surfaceAlt);
    ui::textMuted(customer.getName() + "'s balance");
    ui::pushBold(1.7f);
    ui::textColored(p.primary, money(customer.getWalletBalance()));
    ui::popFont();
    ui::endCard();
    ImGui::Dummy(ImVec2(0, 4));
    ui::patternTag("Card only: WalletTopUp takes a CardPayment");
    ui::textMutedWrapped("Card payments are simulated. Use a test number such as 4242 4242 4242 4242.");

    // Amount and card fields
    float labelWidth = ImGui::CalcTextSize("Card number").x + 34.0f;
    formLabel("Amount", labelWidth);
    ImGui::InputDouble("##topUpAmount", &topUpAmount_, 10.0, 100.0, "%.2f");
    formLabel("Card number", labelWidth);
    if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
    ImGui::InputTextWithHint("##topUpCard", "16 digits", topUpCard_, sizeof topUpCard_);
    ui::textMuted("From " + money(WalletTopUp::MIN_AMOUNT) + " to " + money(WalletTopUp::MAX_AMOUNT)
                  + " per top-up.");

    // Error message, if any
    if (!topUpError_.empty()) {
        ui::icon(Icon::Cross, 18.0f, p.danger);
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, p.danger);
        ui::textWrapped(topUpError_);
        ImGui::PopStyleColor();
    }
    ImGui::Dummy(ImVec2(0, 4));
    if (ui::primaryButton("Pay by card and top up##topUp", ImVec2(-1.0f, 46.0f)) && topUpWallet(customer)) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
}

// =============================================================================================
// Actions
// =============================================================================================

// Makes the chosen dish and opens the toppings dialog.
void GuiApp::startCustomizing(const MenuFactory& factory, const std::string& code) {
    customizeFactory_ = &factory;
    customizeCode_ = code;
    appliedToppings_.clear();
    rebuildCustomized();
    if (!customized_) {
        notify(false, "Unknown item code '" + code + "' in " + factory.getCategoryName() + ".");
        return;
    }
    openCustomize_ = true;
}

// Makes the dish again and wraps it in every chosen topping.
void GuiApp::rebuildCustomized() {
    delete customized_;   // also deletes all its toppings
    customized_ = customizeFactory_->orderItem(customizeCode_);   // Factory Method: make the plain dish
    if (!customized_) return;
    for (const std::string& topping : appliedToppings_) {
        customized_ = ToppingFactory::addTopping(topping, customized_);   // Decorator: wrap once per topping
    }
}

// Strategy: makes the payment the customer picked. Returns nullptr if the wallet is empty.
PaymentStrategy* GuiApp::createPayment(Customer& customer, double total) {
    switch (paymentChoice_) {
        case 1: return new CardPayment(cardNumber_);
        case 2: return new WalletPayment(&customer);
        case 3: {   // Composite: part wallet, rest by cash or card
            double usable = roundToCents(std::min(customer.getWalletBalance(), total));
            if (usable <= 0) return nullptr;
            SplitPayment* split = new SplitPayment();
            split->addPart(new WalletPayment(&customer), std::max(0.01, std::min(walletShare_, usable)));
            if (restChoice_ == 1) {
                split->setRest(new CardPayment(cardNumber_));
            } else {
                split->setRest(new CashPayment());
            }
            return split;
        }
        default: return new CashPayment();
    }
}

// Pays for the cart and sends the order to the kitchen.
void GuiApp::placeOrder(Customer& customer) {
    if (customer.getCart().empty()) {
        notify(false, "Your cart is empty. Add something from the menu first.");
        return;
    }
    // Work out the total
    DeliveryFeeStrategy* fee = feeOptions_[static_cast<std::size_t>(feeChoice_)];
    double subtotal = customer.getCartSubtotal();
    double total = subtotal + fee->calculateFee(subtotal, customer.getDistanceKm());
    PaymentStrategy* payment = createPayment(customer, total);
    if (!payment) {
        notify(false, "The wallet is empty. Top it up first, or choose another payment method.");
        return;
    }
    // Strategy: Checkout uses the chosen fee and payment
    Order* order = new Order(&customer, customer.getCart());
    Checkout checkout;
    checkout.setDeliveryFeeStrategy(fee);
    checkout.setPaymentStrategy(payment);
    bool paid = checkout.checkout(order);
    std::string message = checkout.getMessage();
    delete payment;
    if (!paid) {
        delete order;   // the items stay in the cart
        notify(false, "Payment failed: " + message + " Choose another method.");
        return;
    }
    // Paid: clear the cart and hand the order to the manager
    customer.emptyCartAfterOrder();
    manager_->placeOrder(order);
    cardNumber_[0] = '\0';
    notify(true, "Order " + orderRef(*order) + " placed! " + message);
}

// Checks the new customer form and adds the customer. Returns false on an error.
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
    } else if (!(newTopUp_ == 0 || (newTopUp_ >= WalletTopUp::MIN_AMOUNT && newTopUp_ <= WalletTopUp::MAX_AMOUNT))) {
        formError_ = "The top-up must be 0 (skip) or from " + money(WalletTopUp::MIN_AMOUNT) + " to "
                     + money(WalletTopUp::MAX_AMOUNT) + ".";
    } else {
        formError_.clear();
    }
    if (!formError_.empty()) return false;

    Customer* customer = new Customer(name, address, newDistanceKm_, 0.0);   // wallets start empty
    if (newTopUp_ > 0) {   // the first top-up, by card only
        CardPayment card(newCard_);
        WalletTopUp service;
        if (!service.topUp(customer, &card, newTopUp_)) {
            formError_ = "Top-up failed: " + service.getMessage();
            delete customer;
            return false;   // no charge, no account
        }
    }
    customers_.push_back(customer);
    selectedCustomer_ = customers_.size() - 1;
    notify(true, "Welcome, " + name + "! Your account is ready. Wallet: " + money(customer->getWalletBalance()) + ".");
    return true;
}

// Adds money to the wallet by card. Returns false on an error.
bool GuiApp::topUpWallet(Customer& customer) {
    CardPayment card(topUpCard_);   // top-ups are card only
    WalletTopUp service;
    if (!service.topUp(&customer, &card, topUpAmount_)) {
        topUpError_ = "Top-up failed: " + service.getMessage();
        return false;
    }
    topUpError_.clear();
    topUpCard_[0] = '\0';
    notify(true, service.getMessage());
    return true;
}

// Moves an order to its next step and shows a message.
void GuiApp::advanceOrder(Order& order) {
    try {
        order.next();   // State: the current state picks the next one
        notify(true, orderRef(order) + " is now " + ui::statusLabel(order.getStatus()) + ".");
    } catch (const std::runtime_error& e) {
        notify(false, e.what());
    }
}

// Cancels an order if its state allows it.
void GuiApp::cancelOrder(Order& order) {
    try {
        order.cancel();   // State: the current state says if this is allowed
        notify(true, "Order " + orderRef(order) + " cancelled.");
    } catch (const std::runtime_error& e) {
        notify(false, e.what());
    }
}

// Finds a customer by name, ignoring case. Returns nullptr if not found.
Customer* GuiApp::findCustomer(const std::string& name) const {
    std::string wanted = lowercase(trimmed(name));
    for (Customer* customer : customers_) {
        if (lowercase(customer->getName()) == wanted) return customer;
    }
    return nullptr;
}

// Returns the menu code of a dish, used to pick its picture.
std::string GuiApp::dishCode(const MenuItem* item) const {
    auto found = dishCodes_.find(item->getName());   // decorators keep the dish's own name
    return found != dishCodes_.end() ? found->second : "";
}

// Adds a pop-up message. Keeps only the last 3.
void GuiApp::notify(bool ok, const std::string& message) {
    toasts_.push_back(Toast{ok, message, ImGui::GetTime()});
    if (toasts_.size() > 3) toasts_.erase(toasts_.begin());
}

}  // namespace gui
}  // namespace quickbite
