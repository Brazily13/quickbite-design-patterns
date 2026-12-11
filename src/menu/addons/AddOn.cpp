#include "menu/addons/AddOn.h"

#include <memory>
#include <stdexcept>
#include <utility>

#include "menu/addons/FixedPriceAddOns.h"
#include "menu/addons/LargeSize.h"
#include "util/Format.h"

namespace quickbite {

std::string getLabel(AddOn addOn) {
    switch (addOn) {
        case AddOn::EXTRA_CHEESE:    return ExtraCheese::LABEL;
        case AddOn::BACON:           return Bacon::LABEL;
        case AddOn::EXTRA_SAUCE:     return ExtraSauce::LABEL;
        case AddOn::JALAPENOS:       return Jalapenos::LABEL;
        case AddOn::EXTRA_ICE:       return ExtraIce::LABEL;
        case AddOn::LEMON_SLICE:     return LemonSlice::LABEL;
        case AddOn::FRESH_MINT:      return FreshMint::LABEL;
        case AddOn::WHIPPED_CREAM:   return WhippedCream::LABEL;
        case AddOn::CHOCOLATE_SAUCE: return ChocolateSauce::LABEL;
        case AddOn::CARAMEL_DRIZZLE: return CaramelDrizzle::LABEL;
        case AddOn::ICE_CREAM_SCOOP: return IceCreamScoop::LABEL;
        case AddOn::SPRINKLES:       return Sprinkles::LABEL;
        case AddOn::LARGE_SIZE:      return LargeSize::LABEL;
    }
    throw std::invalid_argument("Unknown add-on.");
}

std::string getPriceText(AddOn addOn) {
    switch (addOn) {
        case AddOn::EXTRA_CHEESE:    return "+" + fixed2(ExtraCheese::PRICE);
        case AddOn::BACON:           return "+" + fixed2(Bacon::PRICE);
        case AddOn::EXTRA_SAUCE:     return "+" + fixed2(ExtraSauce::PRICE);
        case AddOn::JALAPENOS:       return "+" + fixed2(Jalapenos::PRICE);
        case AddOn::EXTRA_ICE:       return "+" + fixed2(ExtraIce::PRICE);
        case AddOn::LEMON_SLICE:     return "+" + fixed2(LemonSlice::PRICE);
        case AddOn::FRESH_MINT:      return "+" + fixed2(FreshMint::PRICE);
        case AddOn::WHIPPED_CREAM:   return "+" + fixed2(WhippedCream::PRICE);
        case AddOn::CHOCOLATE_SAUCE: return "+" + fixed2(ChocolateSauce::PRICE);
        case AddOn::CARAMEL_DRIZZLE: return "+" + fixed2(CaramelDrizzle::PRICE);
        case AddOn::ICE_CREAM_SCOOP: return "+" + fixed2(IceCreamScoop::PRICE);
        case AddOn::SPRINKLES:       return "+" + fixed2(Sprinkles::PRICE);
        case AddOn::LARGE_SIZE:      return "x" + fixed2(LargeSize::MULTIPLIER);
    }
    throw std::invalid_argument("Unknown add-on.");
}

MenuItemPtr applyTo(AddOn addOn, MenuItemPtr item) {
    switch (addOn) {
        case AddOn::EXTRA_CHEESE:    return std::make_shared<ExtraCheese>(std::move(item));
        case AddOn::BACON:           return std::make_shared<Bacon>(std::move(item));
        case AddOn::EXTRA_SAUCE:     return std::make_shared<ExtraSauce>(std::move(item));
        case AddOn::JALAPENOS:       return std::make_shared<Jalapenos>(std::move(item));
        case AddOn::EXTRA_ICE:       return std::make_shared<ExtraIce>(std::move(item));
        case AddOn::LEMON_SLICE:     return std::make_shared<LemonSlice>(std::move(item));
        case AddOn::FRESH_MINT:      return std::make_shared<FreshMint>(std::move(item));
        case AddOn::WHIPPED_CREAM:   return std::make_shared<WhippedCream>(std::move(item));
        case AddOn::CHOCOLATE_SAUCE: return std::make_shared<ChocolateSauce>(std::move(item));
        case AddOn::CARAMEL_DRIZZLE: return std::make_shared<CaramelDrizzle>(std::move(item));
        case AddOn::ICE_CREAM_SCOOP: return std::make_shared<IceCreamScoop>(std::move(item));
        case AddOn::SPRINKLES:       return std::make_shared<Sprinkles>(std::move(item));
        case AddOn::LARGE_SIZE:      return std::make_shared<LargeSize>(std::move(item));
    }
    throw std::invalid_argument("Unknown add-on.");
}

}  // namespace quickbite
