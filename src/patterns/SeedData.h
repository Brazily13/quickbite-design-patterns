#pragma once

#include <vector>
using namespace std;

#include "patterns/Customer.h"

// Adds three sample customers and four sample orders, so the app does not start empty.
void loadSeedData(vector<Customer*>& customers);
