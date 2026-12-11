#pragma once

#include <memory>
#include <string>
#include <vector>

#include "menu/MenuItem.h"
#include "order/OrderSubject.h"
#include "order/state/OrderState.h"

namespace quickbite {

class Customer;

/**
 * A customer's order.
 *
 * Pattern roles:
 *  - State:    CONTEXT. Holds the current OrderState and delegates next()/cancel() to it.
 *  - Observer: CONCRETE SUBJECT. Every state change notifies all attached observers.
 */
class Order : public OrderSubject {
public:
    Order(Customer& customer, std::vector<MenuItemPtr> items);

    // Observers keep pointers to orders, so an order must never be copied.
    Order(const Order&) = delete;
    Order& operator=(const Order&) = delete;

    // ---------------- State pattern: the context delegates to its state ----------------

    /** Move to the next step of the lifecycle. The current state decides what "next" means. */
    void next();

    /** Try to cancel. The current state decides whether that is allowed. */
    void cancel();

    /** Called by state objects only. Changing state is what triggers the observers. */
    void setState(std::shared_ptr<OrderState> newState);

    const OrderState& getState() const { return *state_; }
    std::string getStatus() const      { return state_->getName(); }
    bool isFinished() const            { return state_->isFinal(); }

    /** True if the current state is of type S, e.g. order.isIn<PlacedState>(). */
    template <class S>
    bool isIn() const {
        return dynamic_cast<const S*>(state_.get()) != nullptr;
    }

    // ---------------- Observer pattern: subject ----------------

    void attach(OrderObserver* observer) override;
    void detach(OrderObserver* observer) override;
    void notifyObservers() override;

    // ---------------- Data ----------------

    /** Set once by OrderManager when the order is placed. */
    void assignId(int id);

    /** Filled in by CheckoutService after a successful payment. */
    void setCharges(double deliveryFee, double total, const std::string& paymentMethod,
                    const std::string& deliveryRule);

    double getSubtotal() const;

    int getId() const                               { return id_; }
    Customer& getCustomer() const                   { return *customer_; }
    const std::vector<MenuItemPtr>& getItems() const { return items_; }
    double getDeliveryFee() const                   { return deliveryFee_; }
    double getTotal() const                         { return total_; }
    const std::string& getPaymentMethod() const     { return paymentMethod_; }
    const std::string& getDeliveryRule() const      { return deliveryRule_; }

private:
    int id_ = 0;                          // 0 until OrderManager places the order
    Customer* customer_;
    std::vector<MenuItemPtr> items_;
    std::vector<OrderObserver*> observers_;
    std::shared_ptr<OrderState> state_;

    double deliveryFee_ = 0;
    double total_ = 0;
    std::string paymentMethod_ = "-";
    std::string deliveryRule_ = "-";
};

}  // namespace quickbite
