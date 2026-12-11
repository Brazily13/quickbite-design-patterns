#pragma once

#include <string>
#include <vector>

#include "menu/factory/MenuCategoryFactory.h"

namespace quickbite {

// Factory Method pattern - CONCRETE CREATORS, one per menu category.
// Each one overrides createItem() and decides which concrete dish class to build.

/** Factory Method pattern - CONCRETE CREATOR for "Main Courses". */
class MainCourseFactory : public MenuCategoryFactory {
public:
    std::string getCategoryName() const override;
    std::vector<std::string> getItemCodes() const override;
    std::vector<AddOn> getAddOns() const override;

protected:
    MenuItemPtr createItem(const std::string& code) const override;
};

/** Factory Method pattern - CONCRETE CREATOR for "Sides". */
class SideFactory : public MenuCategoryFactory {
public:
    std::string getCategoryName() const override;
    std::vector<std::string> getItemCodes() const override;
    std::vector<AddOn> getAddOns() const override;

protected:
    MenuItemPtr createItem(const std::string& code) const override;
};

/** Factory Method pattern - CONCRETE CREATOR for "Drinks". */
class DrinkFactory : public MenuCategoryFactory {
public:
    std::string getCategoryName() const override;
    std::vector<std::string> getItemCodes() const override;
    std::vector<AddOn> getAddOns() const override;

protected:
    MenuItemPtr createItem(const std::string& code) const override;
};

/** Factory Method pattern - CONCRETE CREATOR for "Desserts". */
class DessertFactory : public MenuCategoryFactory {
public:
    std::string getCategoryName() const override;
    std::vector<std::string> getItemCodes() const override;
    std::vector<AddOn> getAddOns() const override;

protected:
    MenuItemPtr createItem(const std::string& code) const override;
};

}  // namespace quickbite
