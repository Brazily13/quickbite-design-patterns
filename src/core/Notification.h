#pragma once

#include <string>

namespace quickbite {

/** One message in a customer's inbox (filled by the CustomerNotifier observer). */
class Notification {
public:
    explicit Notification(std::string message);

    const std::string& getMessage() const  { return message_; }
    const std::string& getTimeText() const { return timeText_; }   // "HH:MM" when it arrived
    bool isRead() const                    { return read_; }
    void markRead()                        { read_ = true; }

private:
    std::string message_;
    std::string timeText_;
    bool read_ = false;
};

}  // namespace quickbite
