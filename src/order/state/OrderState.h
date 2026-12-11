#pragma once

#include <stdexcept>
#include <string>

namespace quickbite {

class Order;

/** Thrown when the current state does not allow an action, e.g. cancelling a delivered order. */
class IllegalTransition : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/**
 * State pattern - STATE interface.
 *
 * Each concrete state decides what next() and cancel() do while the order is in that state.
 * Illegal actions throw IllegalTransition with a message the UI can show.
 *
 *   PLACED -> PREPARING -> READY_FOR_PICKUP -> OUT_FOR_DELIVERY -> DELIVERED
 *     |
 *     +-> CANCELLED   (only allowed while PLACED)
 */
class OrderState {
public:
    virtual ~OrderState() = default;

    virtual void next(Order& order) const = 0;
    virtual void cancel(Order& order) const = 0;
    virtual std::string getName() const = 0;
    /** True for DELIVERED and CANCELLED: nothing more can happen. */
    virtual bool isFinal() const = 0;
};

}  // namespace quickbite
