#include "core/Notification.h"

#include <utility>

#include "util/Format.h"

namespace quickbite {

Notification::Notification(std::string message)
    : message_(std::move(message)), timeText_(clockTime("%H:%M")) {}

}  // namespace quickbite
