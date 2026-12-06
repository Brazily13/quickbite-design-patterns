package com.quickbite.core;

import java.time.LocalTime;
import java.time.format.DateTimeFormatter;

/** One message in a customer's inbox (filled by the CustomerNotifier observer). */
public class Notification {
    private static final DateTimeFormatter TIME = DateTimeFormatter.ofPattern("HH:mm");

    private final String message;
    private final LocalTime time = LocalTime.now();
    private boolean read;

    public Notification(String message) {
        this.message = message;
    }

    public String getMessage()  { return message; }
    public String getTimeText() { return time.format(TIME); }
    public boolean isRead()     { return read; }
    public void markRead()      { read = true; }
}
