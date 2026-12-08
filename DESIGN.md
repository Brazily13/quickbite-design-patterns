# QuickBite — Food Ordering & Delivery System (Design Brainstorm)

Java console application · Software Design Patterns Course Project · Team of 5

---

## 1. Problem & Solution (one paragraph each)

**Problem.** Small restaurants take orders over the phone or WhatsApp. Orders get lost or mixed up,
customers keep calling to ask "where is my order?", extras (cheese, size, sauces) are priced by hand
and often wrong, and each payment method or delivery-fee rule is handled ad-hoc.

**Solution.** QuickBite is a console application with four roles — **Customer, Kitchen, Driver, Admin** —
sharing one order system. Customers build orders with customizable items, pay with the method they
choose, and get automatic status notifications. The kitchen and drivers move orders through a strict
lifecycle, and the admin sees all orders and revenue.

---

## 2. Patterns → Team Members

Each member owns one pattern end-to-end: its classes, its console screen, its report section, and its
part of the presentation.

| # | Member | Pattern | Category | Lives in | Problem it solves in QuickBite |
|---|--------|---------|----------|----------|-------------------------------|
| 1 | Member 1 | **Factory Method** + **Singleton** | Creational | `menu`, `core` | Creating menu items without the UI hard-coding `new Burger()`, `new Pizza()`…; one shared `OrderManager` for all roles |
| 2 | Member 2 | **Decorator** | Structural | `menu.addons` | Adding extras (cheese, bacon, large size…) at runtime without a class for every combination |
| 3 | Member 3 | **State** | Behavioral | `order.state` | Order lifecycle rules without a giant `if/switch` on a status string |
| 4 | Member 4 | **Observer** | Behavioral | `notification` | Telling customer / kitchen / driver / admin about status changes without the `Order` knowing them |
| 5 | Member 5 | **Strategy** | Behavioral | `payment`, `delivery` | Swappable payment methods and delivery-fee rules without editing checkout code |

> Shared work: the console UI. Each member builds the screen that uses their pattern (see §5), on top
> of a common `ConsoleUtils` helper.

---

## 3. Classes and Roles per Pattern

### 3.1 Factory Method — Member 1

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Product | `MenuItem` (interface) | `getName()`, `getDescription()`, `getPrice()`; **also the Decorator's Component** |
| Concrete Products | `Burger`, `Pizza`, `Shawarma`, `Fries`, `Soda`, `Juice`, `Cake` | Real menu items with base price |
| Creator | `MenuCategoryFactory` (abstract) | Declares `createItem(String code)`; has `orderItem(code)` that calls it and validates the result |
| Concrete Creators | `MainCourseFactory`, `SideFactory`, `DrinkFactory`, `DessertFactory` | Decide which concrete `MenuItem` to build |

```java
public abstract class MenuCategoryFactory {
    protected abstract MenuItem createItem(String code);   // the factory method
    public abstract List<String> availableCodes();

    public MenuItem orderItem(String code) {                // template that uses it
        MenuItem item = createItem(code);
        if (item == null) throw new IllegalArgumentException("Unknown item: " + code);
        return item;
    }
}
```

### 3.2 Singleton — Member 1

| Class | Responsibility |
|-------|----------------|
| `OrderManager` | The single store of all orders; generates order IDs (`#1001`, `#1002`…); gives Kitchen, Driver and Admin screens the same data |

```java
public final class OrderManager {
    private static OrderManager instance;
    private final List<Order> orders = new ArrayList<>();
    private int nextId = 1001;
    private OrderManager() {}
    public static synchronized OrderManager getInstance() {
        if (instance == null) instance = new OrderManager();
        return instance;
    }
    public Order createOrder(Customer c) { ... }
    public List<Order> findByState(Class<? extends OrderState> s) { ... }
}
```

### 3.3 Decorator — Member 2

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Component | `MenuItem` | Shared with Factory Method |
| Concrete Component | `Burger`, `Pizza`, … | Object being wrapped |
| Decorator | `AddOnDecorator` (abstract, implements `MenuItem`) | Holds a `MenuItem wrapped`; forwards calls |
| Shared base | `FixedPriceAddOn` (abstract, extends `AddOnDecorator`) | Adds a label and a fixed price, written once for 12 add-ons |
| Concrete Decorators | Mains & sides: `ExtraCheese` (+15), `Bacon` (+20), `ExtraSauce` (+5), `Jalapenos` (+8) · Drinks: `ExtraIce` (+2), `LemonSlice` (+3), `FreshMint` (+4) · Desserts: `WhippedCream` (+10), `ChocolateSauce` (+8), `CaramelDrizzle` (+8), `IceCreamScoop` (+20), `Sprinkles` (+5) · `LargeSize` (×1.3, mains/sides/drinks) | Add to the description and price |

Each category factory decides which add-ons fit it through `getAddOns()`, so a cheesecake is offered
dessert toppings and never bacon or jalapeños.

```java
public abstract class AddOnDecorator implements MenuItem {
    protected final MenuItem wrapped;
    protected AddOnDecorator(MenuItem wrapped) { this.wrapped = wrapped; }
    public String getName()        { return wrapped.getName(); }
    public String getDescription() { return wrapped.getDescription(); }
    public double getPrice()       { return wrapped.getPrice(); }
}
public abstract class FixedPriceAddOn extends AddOnDecorator {
    private final String label; private final double extraPrice;
    protected FixedPriceAddOn(MenuItem m, String label, double extraPrice) { super(m); ... }
    public String getDescription() { return wrapped.getDescription() + " + " + label; }
    public double getPrice()       { return wrapped.getPrice() + extraPrice; }
}
public class WhippedCream extends FixedPriceAddOn {
    public WhippedCream(MenuItem m) { super(m, "Whipped Cream", 10.00); }
}
// usage: new IceCreamScoop(new WhippedCream(cheesecake))   -> 50 + 10 + 20 = 80.00
```

### 3.4 State — Member 3

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Context | `Order` | Holds items, customer, totals and the current `OrderState`; delegates `next()` / `cancel()` |
| State | `OrderState` (interface) | `next(Order)`, `cancel(Order)`, `getName()`, `canCancel()` |
| Concrete States | `PlacedState`, `PreparingState`, `ReadyForPickupState`, `OutForDeliveryState`, `DeliveredState`, `CancelledState` | Each defines which transitions are legal |

```
 PLACED ─next─▶ PREPARING ─next─▶ READY_FOR_PICKUP ─next─▶ OUT_FOR_DELIVERY ─next─▶ DELIVERED
   │            (kitchen)          (kitchen → driver)        (driver)                 (final)
   └─cancel─▶ CANCELLED (final)        cancel anywhere else ⇒ "Cannot cancel: …"
```

`Order.setState(...)` calls `notifyObservers()`. That one line connects **State** to **Observer**.

### 3.5 Observer — Member 4

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Subject | `OrderSubject` (interface) — implemented by `Order` | `attach`, `detach`, `notifyObservers` |
| Observer | `OrderObserver` (interface) | `update(Order order)` |
| Concrete Observers | `CustomerNotifier` | Puts a message in the customer's inbox ("Your order #1003 is out for delivery") |
| | `KitchenDisplay` | Adds new PLACED orders to the kitchen queue |
| | `DriverDispatcher` | When an order is ready, adds it to the drivers' pickup list |
| | `SalesReport` | On DELIVERED, adds to revenue; on CANCELLED, records it |
| | `LiveFeedObserver` (in `ui`) | Prints `[live] Order #1003 is now PREPARING` as changes happen. It was added later without touching `Order`, which shows the extensibility in the demo |

New channel later (SMS, Email)? Write one class and `attach` it. `Order` doesn't change.

### 3.6 Strategy — Member 5

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Context | `CheckoutService` | Computes subtotal + delivery fee, then pays using the chosen strategies |
| Strategy A | `PaymentStrategy` | `boolean pay(double amount)`, `getMethodName()` |
| Concrete A | `CashOnDelivery`, `CardPayment` (simulated, shows masked `**** 4242`), `WalletPayment` (checks balance) | |
| Strategy B | `DeliveryFeeStrategy` | `double calculateFee(Order o)` |
| Concrete B | `FlatFee` (20), `DistanceBasedFee` (5/km), `FreeAboveThreshold` (free over 300) | |

```java
public class CheckoutService {
    private PaymentStrategy payment;
    private DeliveryFeeStrategy deliveryFee;
    public void setPaymentStrategy(PaymentStrategy p)      { this.payment = p; }
    public void setDeliveryFeeStrategy(DeliveryFeeStrategy d) { this.deliveryFee = d; }
    public boolean checkout(Order order) {
        double total = order.getSubtotal() + deliveryFee.calculateFee(order);
        order.setTotal(total);
        return payment.pay(total);
    }
}
```

---

## 4. Package Structure

```
src/com/quickbite/
├── Main.java                      // starts ConsoleApp
├── core/        OrderManager (Singleton), Customer
├── menu/        MenuItem, Burger, Pizza, … , MenuCategoryFactory + 4 concrete factories
│   └── addons/  AddOnDecorator, ExtraCheese, Bacon, ExtraSauce, Jalapenos, LargeSize
├── order/       Order, OrderSubject
│   └── state/   OrderState, PlacedState, PreparingState, OutForDeliveryState, DeliveredState, CancelledState
├── notification/ OrderObserver, CustomerNotifier, KitchenDisplay, DriverDispatcher, SalesReport
├── payment/     PaymentStrategy, CashOnDelivery, CardPayment, WalletPayment, CheckoutService
├── delivery/    DeliveryFeeStrategy, FlatFee, DistanceBasedFee, FreeAboveThreshold
└── ui/          ConsoleApp, ConsoleUtils, CustomerScreen, KitchenScreen, DriverScreen, AdminScreen
```

**Design rule for low coupling:** only the `ui` package calls `System.out` or `Scanner`. Pattern
classes return data or throw exceptions, so they can be tested and explained without the console.

---

## 5. Console Design

Plain ASCII box-drawing so it works in IntelliJ, Windows CMD and macOS Terminal. ANSI colors are
optional, behind a `ConsoleUtils.COLORS_ON` flag (green = success, yellow = status, red = error).

### 5.1 Main menu (role selection)

```
+==============================================+
|              Q U I C K B I T E               |
|        Food Ordering & Delivery System       |
+==============================================+
  1) Customer
  2) Kitchen
  3) Driver
  4) Admin / Reports
  0) Exit
----------------------------------------------
  Select > _
```

### 5.2 Customer menu

```
+---------------- CUSTOMER: Ahmed --------------+
  1) Browse menu & add items
  2) View cart (3 items)
  3) Checkout
  4) Track my orders
  5) Notifications  (2 new)        <- Observer inbox
  0) Back
```

### 5.3 Browse → Factory Method

```
+---------------- MENU: Main Courses -----------+
  CODE  ITEM                         PRICE
  B1    Classic Burger               85.00
  B2    Double Burger               120.00
  P1    Margherita Pizza            110.00
  S1    Chicken Shawarma             65.00
----------------------------------------------
  Categories: [1] Mains [2] Sides [3] Drinks [4] Desserts
  Enter code to add (or 0 to go back) > B1
```

### 5.4 Customize → Decorator (loop until done)

```
+---------------- CUSTOMIZE: Classic Burger ----+
  Current: Classic Burger + Extra Cheese             100.00
  ----------------------------------------------
  1) Extra Cheese   +15.00
  2) Bacon          +20.00
  3) Extra Sauce     +5.00
  4) Jalapenos       +8.00
  5) Large Size      x1.30
  0) Done - add to cart
  > 2
  Current: Classic Burger + Extra Cheese + Bacon     120.00
```

### 5.5 Cart & checkout → Strategy

```
+---------------- CART ------------------------+
  1. Classic Burger + Extra Cheese + Bacon   120.00
  2. Fries (Large)                            39.00
  3. Soda                                     15.00
  ----------------------------------------------
  Subtotal                                   174.00

  Delivery option:  1) Flat (20)  2) By distance  3) Free over 300
  > 2   Distance in km > 4
  Delivery fee (DistanceBased, 4 km)          20.00
  TOTAL                                      194.00

  Pay with:  1) Cash on delivery  2) Card  3) Wallet (balance 150.00)
  > 3
  [X] Wallet payment failed: insufficient balance. Choose another method.
  > 1
  [OK] Order #1003 placed - pay 194.00 cash on delivery.
```

### 5.6 Kitchen → State (+ Observer firing)

```
+---------------- KITCHEN QUEUE ---------------+
  ID     CUSTOMER   STATUS       ITEMS
  #1003  Ahmed      PLACED       3
  #1004  Sara       PREPARING    1
----------------------------------------------
  1) Start preparing   2) Mark ready for pickup   3) Cancel order   0) Back
  > 1   Order id > 1003
  [OK] #1003: PLACED -> PREPARING
  [notify] Customer Ahmed: "Your order #1003 is being prepared"
```

Invalid transition (State pattern protects the rule):

```
  > 3   Order id > 1004
  [X] Cannot cancel #1004: order is already PREPARING.
```

### 5.7 Driver

```
+---------------- DRIVER: Pickups -------------+
  #1003  Ahmed  - 12 Nile St.  - 194.00 (Cash)
  1) Pick up (-> OUT_FOR_DELIVERY)   2) Mark delivered   0) Back
```

### 5.8 Admin / Reports (from `SalesReport` observer)

```
+---------------- ADMIN REPORT ----------------+
  Orders total: 12   Delivered: 9   Cancelled: 1   Active: 2
  Revenue:  1,845.00
  By payment:  Cash 980.00 | Card 640.00 | Wallet 225.00
```

---

## 6. End-to-End Flow (Component Interaction)

1. Customer picks `B1` → `MainCourseFactory.orderItem("B1")` returns a `Burger` **(Factory Method)**
2. Adds cheese + bacon → `new Bacon(new ExtraCheese(burger))` **(Decorator)**
3. Checkout → `CheckoutService` uses `DistanceBasedFee` + `CashOnDelivery` **(Strategy)**
4. `OrderManager.getInstance().createOrder(...)` stores it, attaches the 4 observers **(Singleton)**
5. Order starts in `PlacedState`; kitchen calls `order.next()` → `PreparingState` **(State)**
6. `setState` → `notifyObservers()` → customer inbox, kitchen, driver and sales updated **(Observer)**

A UML **sequence diagram** of this flow covers the report's "Component Interaction" section.

---

## 7. "Without the Pattern" Comparison (for the Evaluation section)

| Pattern | Without it | With it |
|---------|-----------|---------|
| Factory Method | UI full of `if (code.equals("B1")) new Burger()…`; adding a dish edits the UI | Add a product class + one line in its factory |
| Singleton | Each screen holds its own order list, so the kitchen can't see customer orders | One shared instance, one source of truth |
| Decorator | `BurgerWithCheese`, `BurgerWithCheeseAndBacon`, … (exponential classes) | 5 decorators combine freely at runtime |
| State | `switch(status)` inside every method of `Order`, repeated and easy to break | Each state class owns its rules; new state = new class |
| Observer | `Order` calls `customer.notify()`, `kitchen.add()`, `report.add()` directly (tight coupling) | `Order` only knows `OrderObserver`; attach new listeners freely |
| Strategy | `if (method == "cash") … else if ("card") …` inside checkout | New payment/fee rule = new class, checkout untouched (Open/Closed) |

---

## 8. UML Class Diagram (early draft)

> Final, report-ready diagrams are in [docs/uml/](docs/uml/README.md): a full class diagram, one per pattern,
> and an order state machine.

```mermaid
classDiagram
    class MenuItem {<<interface>> +getName() +getDescription() +getPrice()}
    class Burger
    class Pizza
    MenuItem <|.. Burger
    MenuItem <|.. Pizza

    class MenuCategoryFactory {<<abstract>> #createItem(code) MenuItem +orderItem(code) MenuItem}
    MenuCategoryFactory <|-- MainCourseFactory
    MenuCategoryFactory <|-- DrinkFactory
    MenuCategoryFactory ..> MenuItem : creates

    class AddOnDecorator {<<abstract>> #wrapped: MenuItem}
    MenuItem <|.. AddOnDecorator
    AddOnDecorator o-- MenuItem : wraps
    AddOnDecorator <|-- ExtraCheese
    AddOnDecorator <|-- Bacon
    AddOnDecorator <|-- LargeSize

    class Order {-state: OrderState -items: List~MenuItem~ +next() +cancel() +setState(s)}
    Order o-- MenuItem
    class OrderState {<<interface>> +next(Order) +cancel(Order) +getName()}
    Order --> OrderState
    OrderState <|.. PlacedState
    OrderState <|.. PreparingState
    OrderState <|.. ReadyForPickupState
    OrderState <|.. OutForDeliveryState
    OrderState <|.. DeliveredState
    OrderState <|.. CancelledState

    class OrderSubject {<<interface>> +attach(o) +detach(o) +notifyObservers()}
    OrderSubject <|.. Order
    class OrderObserver {<<interface>> +update(Order)}
    Order o-- OrderObserver
    OrderObserver <|.. CustomerNotifier
    OrderObserver <|.. KitchenDisplay
    OrderObserver <|.. DriverDispatcher
    OrderObserver <|.. SalesReport

    class CheckoutService {+checkout(Order) bool}
    class PaymentStrategy {<<interface>> +pay(amount) bool}
    class DeliveryFeeStrategy {<<interface>> +calculateFee(Order) double}
    CheckoutService --> PaymentStrategy
    CheckoutService --> DeliveryFeeStrategy
    PaymentStrategy <|.. CashOnDelivery
    PaymentStrategy <|.. CardPayment
    PaymentStrategy <|.. WalletPayment
    DeliveryFeeStrategy <|.. FlatFee
    DeliveryFeeStrategy <|.. DistanceBasedFee
    DeliveryFeeStrategy <|.. FreeAboveThreshold

    class OrderManager {<<singleton>> -instance$ +getInstance()$ +createOrder()}
    OrderManager o-- Order
```

---

## 9. Build Order (so 5 people don't block each other)

1. **Day 1, together:** agree on the shared interfaces — `MenuItem`, `OrderState`, `OrderObserver`,
   `PaymentStrategy`, `DeliveryFeeStrategy` — and the `Order` skeleton. Commit them first.
2. **In parallel:** each member implements their pattern against those interfaces, with a tiny
   `main` test.
3. **Integrate:** wire everything in `ConsoleApp`; each member plugs in their screen.
4. **Seed data:** 2–3 sample customers and orders preloaded so the demo starts with a populated kitchen.
5. **Demo rehearsal:** follow §6 live. Each member narrates their step and pattern.

---

## 10. Open Questions

- Deadline / discussion date? (Sets the timeline.)
- Java version (17+ lets us use `record` and switch expressions)?
- Save orders to a file between runs, or in-memory only? (In-memory is enough for the rubric.)
- Restaurant theme / name. "QuickBite" is a placeholder.
