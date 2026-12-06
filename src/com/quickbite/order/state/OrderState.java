package com.quickbite.order.state;

import com.quickbite.order.Order;

/**
 * State pattern - STATE interface.
 *
 * Each concrete state decides what next() and cancel() do while the order is in that state.
 * Illegal actions throw IllegalStateException with a message the UI can show.
 *
 *   PLACED -> PREPARING -> READY_FOR_PICKUP -> OUT_FOR_DELIVERY -> DELIVERED
 *     |
 *     +-> CANCELLED   (only allowed while PLACED)
 */
public interface OrderState {
    void next(Order order);
    void cancel(Order order);
    String getName();
    /** True for DELIVERED and CANCELLED: nothing more can happen. */
    boolean isFinal();
}
