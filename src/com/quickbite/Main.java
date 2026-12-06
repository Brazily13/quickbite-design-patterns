package com.quickbite;

import com.quickbite.ui.ConsoleApp;
import com.quickbite.ui.ConsoleUtils;

/**
 * QuickBite - Food Ordering &amp; Delivery System.
 * Run with --no-color if your console shows strange characters like "[32m".
 */
public class Main {
    public static void main(String[] args) {
        for (String arg : args) {
            if (arg.equals("--no-color")) {
                ConsoleUtils.colorsOn = false;
            }
        }
        new ConsoleApp().run();
    }
}
