#pragma once

#include <memory>
#include <vector>

#include "core/Customer.h"

namespace quickbite {

/**
 * Sample customers and orders so the demo starts with a busy restaurant. Orders are created through
 * the same factories, decorators, strategies and states as real ones.
 */
class SeedData {
public:
    static void load(std::vector<std::unique_ptr<Customer>>& customers);
};

}  // namespace quickbite
