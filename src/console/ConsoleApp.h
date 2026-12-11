#pragma once

#include <memory>
#include <string>
#include <vector>

#include "core/Customer.h"
#include "menu/factory/MenuCategoryFactory.h"

namespace quickbite {
namespace console {

/** Main menu: pick a role and open its screen. */
class ConsoleApp {
public:
    ConsoleApp();
    void run();

private:
    Customer* chooseCustomer();
    Customer* createCustomer();
    Customer* findCustomer(const std::string& name) const;

    std::vector<std::unique_ptr<Customer>> customers_;
    std::vector<std::unique_ptr<MenuCategoryFactory>> menu_;
};

}  // namespace console
}  // namespace quickbite
