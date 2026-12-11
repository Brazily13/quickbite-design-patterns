#include "menu/factory/MenuCategoryFactory.h"

#include <cctype>
#include <stdexcept>

#include "util/Format.h"

namespace quickbite {

MenuItemPtr MenuCategoryFactory::orderItem(const std::string& code) const {
    std::string normalized = trimmed(code);
    if (normalized.empty()) {
        throw std::invalid_argument("Please enter an item code.");
    }
    for (char& c : normalized) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    MenuItemPtr item = createItem(normalized);   // the subclass picks the concrete class
    if (!item) {
        throw std::invalid_argument("Unknown item code '" + code + "' in " + getCategoryName() + ".");
    }
    return item;
}

std::vector<std::pair<std::string, MenuItemPtr>> MenuCategoryFactory::getMenu() const {
    std::vector<std::pair<std::string, MenuItemPtr>> menu;
    for (const std::string& code : getItemCodes()) {
        menu.emplace_back(code, createItem(code));
    }
    return menu;
}

}  // namespace quickbite
