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
        for (int i = 0; i < customers.size(); i++) {
            Customer c = customers.get(i);
            println((i + 1) + ") " + pad(c.getName(), 8) + pad(c.getAddress(), 18)
                    + "wallet " + money(c.getWalletBalance()));
        }
        println("0) Back");
        int choice = readInt("Select", 0, customers.size());
        return choice == 0 ? null : customers.get(choice - 1);
    }
}
