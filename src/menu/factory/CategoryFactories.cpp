#include "menu/factory/CategoryFactories.h"

#include <memory>

#include "menu/items/MenuItems.h"

namespace quickbite {

// ---------------- Main courses ----------------

std::string MainCourseFactory::getCategoryName() const {
    return "Main Courses";
}

std::vector<std::string> MainCourseFactory::getItemCodes() const {
    return {"B1", "B2", "P1", "P2", "S1"};
}

std::vector<AddOn> MainCourseFactory::getAddOns() const {
    return {AddOn::EXTRA_CHEESE, AddOn::BACON, AddOn::EXTRA_SAUCE, AddOn::JALAPENOS, AddOn::LARGE_SIZE};
}

MenuItemPtr MainCourseFactory::createItem(const std::string& code) const {
    if (code == "B1") return std::make_shared<ClassicBurger>();
    if (code == "B2") return std::make_shared<DoubleBurger>();
    if (code == "P1") return std::make_shared<MargheritaPizza>();
    if (code == "P2") return std::make_shared<PepperoniPizza>();
    if (code == "S1") return std::make_shared<ChickenShawarma>();
    return nullptr;
}

// ---------------- Sides ----------------

std::string SideFactory::getCategoryName() const {
    return "Sides";
}

std::vector<std::string> SideFactory::getItemCodes() const {
    return {"F1", "F2", "F3"};
}

std::vector<AddOn> SideFactory::getAddOns() const {
    return {AddOn::EXTRA_CHEESE, AddOn::BACON, AddOn::EXTRA_SAUCE, AddOn::JALAPENOS, AddOn::LARGE_SIZE};
}

MenuItemPtr SideFactory::createItem(const std::string& code) const {
    if (code == "F1") return std::make_shared<Fries>();
    if (code == "F2") return std::make_shared<OnionRings>();
    if (code == "F3") return std::make_shared<GardenSalad>();
    return nullptr;
}

// ---------------- Drinks ----------------

std::string DrinkFactory::getCategoryName() const {
    return "Drinks";
}

std::vector<std::string> DrinkFactory::getItemCodes() const {
    return {"D1", "D2", "D3"};
}

std::vector<AddOn> DrinkFactory::getAddOns() const {
    return {AddOn::EXTRA_ICE, AddOn::LEMON_SLICE, AddOn::FRESH_MINT, AddOn::LARGE_SIZE};
}

MenuItemPtr DrinkFactory::createItem(const std::string& code) const {
    if (code == "D1") return std::make_shared<Soda>();
    if (code == "D2") return std::make_shared<OrangeJuice>();
    if (code == "D3") return std::make_shared<Water>();
    return nullptr;
}

// ---------------- Desserts ----------------

std::string DessertFactory::getCategoryName() const {
    return "Desserts";
}

std::vector<std::string> DessertFactory::getItemCodes() const {
    return {"K1", "K2"};
}

std::vector<AddOn> DessertFactory::getAddOns() const {
    return {AddOn::WHIPPED_CREAM, AddOn::CHOCOLATE_SAUCE, AddOn::CARAMEL_DRIZZLE,
            AddOn::ICE_CREAM_SCOOP, AddOn::SPRINKLES};
}

MenuItemPtr DessertFactory::createItem(const std::string& code) const {
    if (code == "K1") return std::make_shared<ChocolateCake>();
    if (code == "K2") return std::make_shared<Cheesecake>();
    return nullptr;
}

}  // namespace quickbite
