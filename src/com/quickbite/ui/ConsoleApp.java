package com.quickbite.ui;

import com.quickbite.SeedData;
import com.quickbite.core.Customer;
import com.quickbite.core.OrderManager;
import com.quickbite.menu.factory.*;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

import static com.quickbite.ui.ConsoleUtils.*;

/** Main menu: pick a role and open its screen. */
public class ConsoleApp {
    private final List<Customer> customers = new ArrayList<>();
    private final List<MenuCategoryFactory> menu = Arrays.asList(
            new MainCourseFactory(), new SideFactory(), new DrinkFactory(), new DessertFactory());

    public void run() {
        SeedData.load(customers);
        OrderManager.getInstance().addGlobalObserver(new LiveFeedObserver());

        while (true) {
            banner();
            println("1) Customer");
            println("2) Kitchen");
            println("3) Driver");
            println("4) Admin / Reports");
            println("0) Exit");
            line();
            switch (readInt("Select", 0, 4)) {
                case 1:
                    Customer customer = chooseCustomer();
                    if (customer != null) new CustomerScreen(customer, menu).show();
                    break;
                case 2: new KitchenScreen().show(); break;
                case 3: new DriverScreen().show(); break;
                case 4: new AdminScreen().show(); break;
                default:
                    println("Goodbye!");
                    return;
            }
        }
    }

    private Customer chooseCustomer() {
        header("WHO ARE YOU?");
        int newCustomerOption = customers.size() + 1;
        int numberWidth = (newCustomerOption + ") ").length();      // "9) " vs "10) " stays aligned
        int nameWidth = columnWidth("", customers, Customer::getName);
        int addressWidth = columnWidth("", customers, Customer::getAddress);
        for (int i = 0; i < customers.size(); i++) {
            Customer c = customers.get(i);
            println(pad((i + 1) + ")", numberWidth) + pad(c.getName(), nameWidth) + pad(c.getAddress(), addressWidth)
                    + "wallet " + money(c.getWalletBalance()));
        }
        println(pad(newCustomerOption + ")", numberWidth) + "+ New customer");
        println("0) Back");
        int choice = readInt("Select", 0, newCustomerOption);
        if (choice == 0) return null;
        if (choice == newCustomerOption) return createCustomer();
        return customers.get(choice - 1);
    }

    /** Sign-up: asks for the details, creates the customer and logs them straight in. */
    private Customer createCustomer() {
        header("NEW CUSTOMER");
        println("Enter 0 as the name to cancel.");
        String name;
        while (true) {
            name = readText("Name", 20);
            if (name.equals("0")) return null;
            if (findCustomer(name) == null) break;
            error("A customer called " + name + " already exists. Please pick another name.");
        }
        String address = readText("Delivery address", 30);
        double distanceKm = readDouble("Distance from the restaurant in km", 0.1, 50);
        double wallet = readDouble("Starting wallet balance (0 for none)", 0, 10000);

        Customer customer = new Customer(name, address, distanceKm, wallet);
        customers.add(customer);
        success("Welcome, " + customer.getName() + "! Your account is ready.");
        return customer;
    }

    private Customer findCustomer(String name) {
        for (Customer c : customers) {
            if (c.getName().equalsIgnoreCase(name.trim())) return c;
        }
        return null;
    }
}
