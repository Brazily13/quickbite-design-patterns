package com.quickbite.menu;

/**
 * Something a customer can order.
 *
 * Pattern roles:
 *  - Factory Method: the PRODUCT interface (factories return MenuItem).
 *  - Decorator:      the COMPONENT interface (add-ons wrap a MenuItem and are MenuItems themselves).
 */
public interface MenuItem {
    String getName();
    String getDescription();
    double getPrice();
}
