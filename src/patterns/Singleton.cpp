#include "patterns/Singleton.h"

// Starts empty. getInstance() creates the manager on first use.
OrderManager* OrderManager::uniqueInstance = nullptr;
