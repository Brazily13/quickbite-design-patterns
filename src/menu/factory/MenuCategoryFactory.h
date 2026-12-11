#pragma once

#include <string>
#include <utility>
#include <vector>

#include "menu/MenuItem.h"
#include "menu/addons/AddOn.h"

namespace quickbite {

/**
 * Factory Method pattern - CREATOR.
 *
 * Declares the factory method createItem(). Subclasses (one per menu category) decide which
 * concrete MenuItem class to instantiate, so the UI never writes std::make_shared<ClassicBurger>().
 */
class MenuCategoryFactory {
public:
    virtual ~MenuCategoryFactory() = default;

    virtual std::string getCategoryName() const = 0;
    virtual std::vector<std::string> getItemCodes() const = 0;

    /** The add-ons that make sense for this category (no bacon on cheesecake). */
    virtual std::vector<AddOn> getAddOns() const = 0;

    /** Uses the factory method and adds validation shared by every category. */
    MenuItemPtr orderItem(const std::string& code) const;

    /** (code, item) pairs in display order. Used by the UI to show the menu. */
    std::vector<std::pair<std::string, MenuItemPtr>> getMenu() const;

protected:
    /** The factory method: returns a new item for the code, or nullptr if the code is unknown. */
    virtual MenuItemPtr createItem(const std::string& code) const = 0;
};

}  // namespace quickbite
