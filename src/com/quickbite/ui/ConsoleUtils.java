package com.quickbite.ui;

import java.util.List;
import java.util.Locale;
import java.util.Scanner;
import java.util.function.Function;

/**
 * All console input/output helpers. Only the ui package prints or reads input; the pattern
 * classes stay free of System.out (low coupling, easy to explain and test).
 */
public final class ConsoleUtils {
    public static final int WIDTH = 56;
    public static boolean colorsOn = true;

    private static final String RESET  = "\u001B[0m";
    private static final String BOLD   = "\u001B[1m";
    private static final String RED    = "\u001B[31m";
    private static final String GREEN  = "\u001B[32m";
    private static final String YELLOW = "\u001B[33m";
    private static final String CYAN   = "\u001B[36m";

    private static final Scanner SCANNER = new Scanner(System.in);

    private ConsoleUtils() {
    }

    // ---------------- Output ----------------

    public static void banner() {
        String edge = "+" + repeat('=', WIDTH - 2) + "+";
        System.out.println();
        System.out.println(paint(CYAN, edge));
        System.out.println(paint(CYAN, "|") + paint(BOLD, center("Q U I C K B I T E", WIDTH - 2)) + paint(CYAN, "|"));
        System.out.println(paint(CYAN, "|") + center("Food Ordering & Delivery System", WIDTH - 2) + paint(CYAN, "|"));
        System.out.println(paint(CYAN, edge));
    }

    public static void header(String title) {
        String text = " " + title + " ";
        int dashes = Math.max(4, WIDTH - 2 - text.length());
        int left = dashes / 2;
        int right = dashes - left;
        System.out.println();
        System.out.println(paint(CYAN, "+" + repeat('-', left) + text + repeat('-', right) + "+"));
    }

    public static void line() {
        System.out.println("  " + repeat('-', WIDTH - 4));
    }

    public static void println(String text) {
        System.out.println("  " + text);
    }

    public static void blank() {
        System.out.println();
    }

    public static void success(String message) {
        System.out.println(paint(GREEN, "  [OK] " + message));
    }

    public static void error(String message) {
        System.out.println(paint(RED, "  [X] " + message));
    }

    public static void live(String message) {
        System.out.println(paint(YELLOW, "  [live] " + message));
    }

    public static String bold(String text) {
        return paint(BOLD, text);
    }

    // ---------------- Input ----------------

    public static String readLine(String prompt) {
        System.out.print("  " + prompt + " > ");
        if (!SCANNER.hasNextLine()) {
            System.out.println();
            System.out.println("  Input closed. Goodbye!");
            System.exit(0);
        }
        return SCANNER.nextLine().trim();
    }

    public static int readInt(String prompt, int min, int max) {
        while (true) {
            String text = readLine(prompt);
            try {
                int value = Integer.parseInt(text);
                if (value >= min && value <= max) {
                    return value;
                }
            } catch (NumberFormatException ignored) {
                // fall through to the error message
            }
            error("Please enter a number from " + min + " to " + max + ".");
        }
    }

    /** Decimal input such as a distance or an amount of money, kept within [min, max]. */
    public static double readDouble(String prompt, double min, double max) {
        while (true) {
            String text = readLine(prompt);
            try {
                double value = Double.parseDouble(text);
                if (value >= min && value <= max) {
                    return value;
                }
            } catch (NumberFormatException ignored) {
                // fall through to the error message
            }
            error("Please enter a number from " + plain(min) + " to " + plain(max) + ".");
        }
    }

    /** Text input that cannot be empty and is at most maxLength characters. */
    public static String readText(String prompt, int maxLength) {
        while (true) {
            String text = readLine(prompt);
            if (!text.isEmpty() && text.length() <= maxLength) {
                return text;
            }
            error(text.isEmpty() ? "This field cannot be empty."
                                 : "Please keep it to " + maxLength + " characters or fewer.");
        }
    }

    public static void pause() {
        readLine("Press Enter to continue");
    }

    // ---------------- Formatting ----------------

    public static String money(double value) {
        return String.format(Locale.US, "%,.2f", value);
    }

    /** 50.0 -> "50", 0.10 -> "0.1" (for messages). */
    private static String plain(double value) {
        return java.math.BigDecimal.valueOf(value).stripTrailingZeros().toPlainString();
    }

    /** Spaces kept between two table columns. */
    public static final int COLUMN_GAP = 2;

    /**
     * Width of a table column: fits the header and the longest value, plus a gap.
     * Long values (e.g. a long customer name) push the next column right instead of touching it,
     * while short values keep the column as narrow as the header.
     */
    public static <T> int columnWidth(String header, List<T> rows, Function<T, String> value) {
        int width = header.length();
        for (T row : rows) {
            width = Math.max(width, value.apply(row).length());
        }
        return width + COLUMN_GAP;
    }

    /** Pads to the right without cutting long text. */
    public static String pad(String text, int width) {
        return String.format("%-" + width + "s", text);
    }

    public static String padLeft(String text, int width) {
        return String.format("%" + width + "s", text);
    }

    public static String repeat(char c, int count) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < count; i++) {
            sb.append(c);
        }
        return sb.toString();
    }

    private static String center(String text, int width) {
        int left = Math.max(0, (width - text.length()) / 2);
        int right = Math.max(0, width - text.length() - left);
        return repeat(' ', left) + text + repeat(' ', right);
    }

    private static String paint(String color, String text) {
        return colorsOn ? color + text + RESET : text;
    }
}
