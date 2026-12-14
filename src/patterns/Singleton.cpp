#include "patterns/Singleton.h"

// The one static pointer starts empty. getInstance() creates the manager the first time it is asked.
OrderManager* OrderManager::uniqueInstance = nullptr;
