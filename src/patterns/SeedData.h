#pragma once

#include <vector>
using namespace std;

#include "patterns/Customer.h"

// Three sample customers and four orders, so the app starts with a busy restaurant.
// The orders are made with the same factories, decorators, strategies and states as real ones.
void loadSeedData(vector<Customer*>& customers);
