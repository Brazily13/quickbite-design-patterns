package com.quickbite.order;

import com.quickbite.notification.OrderObserver;

/** Observer pattern - SUBJECT interface. */
public interface OrderSubject {
    void attach(OrderObserver observer);
    void detach(OrderObserver observer);
    void notifyObservers();
}
