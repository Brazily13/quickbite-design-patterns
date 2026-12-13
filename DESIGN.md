# QuickBite — Food Ordering & Delivery System (Design)

C++17 application (window + console) · Software Design Patterns Course Project · Team of 5

---

## 1. Problem & Solution (one paragraph each)

**Problem.** Small restaurants take orders over the phone or WhatsApp. Orders get lost or mixed up,
customers keep calling to ask "where is my order?", extras (cheese, size, sauces) are priced by hand
and often wrong, and each payment method or delivery-fee rule is handled ad-hoc.

**Solution.** QuickBite is an application with four roles — **Customer, Kitchen, Driver, Admin** —
sharing one order system. Customers build orders with customizable items, pay with the method they
choose, and get automatic status notifications. The kitchen and drivers move orders through a strict
lifecycle, and the admin sees all orders and revenue. It runs as a desktop window (Dear ImGui) or in a
console; both use the same pattern code.

---

## 2. Patterns → Team Members

Each member owns one pattern end-to-end: its classes, the part of the UI that shows it, its report
section, and its part of the presentation.

| # | Member | Pattern | Category | Lives in (`src/`) | Problem it solves in QuickBite |
|---|--------|---------|----------|-------------------|-------------------------------|
| 1 | Member 1 | **Factory Method** + **Singleton** | Creational | `menu/`, `core/` | Creating menu items without the UI hard-coding `make_shared<ClassicBurger>()`…; one shared `OrderManager` for all roles |
| 2 | Member 2 | **Decorator** + **Composite** | Structural | `menu/addons/`, `payment/SplitPayment` | Adding extras (cheese, bacon, large size…) at runtime without a class for every combination; paying one order with several methods (part wallet, the rest by cash or card) |
| 3 | Member 3 | **State** | Behavioral | `order/state/` | Order lifecycle rules without a giant `if/switch` on a status string |
| 4 | Member 4 | **Observer** | Behavioral | `notification/` | Telling customer / kitchen / driver / admin about status changes without the `Order` knowing them |
| 5 | Member 5 | **Strategy** | Behavioral | `payment/`, `delivery/` | Swappable payment methods and delivery-fee rules without editing checkout code |

> Shared work: the two front ends (`console/` and `gui/`). Each member presents the screen or tab
> that uses their pattern.

C++ note: C++ has no `interface` keyword, so *interfaces* are written as abstract classes whose functions are all pure virtual
(`virtual ... = 0`) with a virtual destructor. The UML diagrams still mark them «interface».

---

## 3. Classes and Roles per Pattern

### 3.1 Factory Method — Member 1

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Product | `MenuItem` (interface) | `getName()`, `getDescription()`, `getPrice()`; **also the Decorator's Component** |
| Concrete Products | `ClassicBurger`, `DoubleBurger`, `MargheritaPizza`, `PepperoniPizza`, `ChickenShawarma`, `Fries`, `OnionRings`, `GardenSalad`, `Soda`, `OrangeJuice`, `Water`, `ChocolateCake`, `Cheesecake` (all extend `BaseMenuItem`) | Real menu items with a base price |
| Creator | `MenuCategoryFactory` (abstract) | Declares `createItem(code)`; `orderItem(code)` calls it and validates the result |
| Concrete Creators | `MainCourseFactory`, `SideFactory`, `DrinkFactory`, `DessertFactory` | Decide which concrete `MenuItem` to build |

```cpp
class MenuCategoryFactory {
public:
    virtual ~MenuCategoryFactory() = default;
    virtual std::string getCategoryName() const = 0;
    virtual std::vector<AddOn> getAddOns() const = 0;
    MenuItemPtr orderItem(const std::string& code) const;     // uses the factory method
protected:
    virtual MenuItemPtr createItem(const std::string& code) const = 0;   // the factory method
};

MenuItemPtr DrinkFactory::createItem(const std::string& code) const {
    if (code == "D1") return std::make_shared<Soda>();
    if (code == "D2") return std::make_shared<OrangeJuice>();
    if (code == "D3") return std::make_shared<Water>();
    return nullptr;
}
```

`MenuItemPtr` is `std::shared_ptr<const MenuItem>`: items never change after they are made, so a cart,
an order and a decorator can share one safely, and it is freed when the last owner lets go.

### 3.2 Singleton — Member 1

| Class | Responsibility |
|-------|----------------|
| `OrderManager` | The single owner of all orders; gives IDs (`#1001`, `#1002`…); attaches the shared observers; gives every screen and tab the same data |

```cpp
class OrderManager {
public:
    static OrderManager& getInstance() {
        static OrderManager instance;     // created once, on first use (thread-safe since C++11)
        return instance;
    }
    OrderManager(const OrderManager&) = delete;            // no copies
    OrderManager& operator=(const OrderManager&) = delete;
    Order& placeOrder(std::unique_ptr<Order> order);       // takes ownership of the order
private:
    OrderManager() = default;                              // nobody else can create one
    std::vector<std::unique_ptr<Order>> orders_;
    int nextId_ = 1001;
};
```

### 3.3 Decorator — Member 2

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Component | `MenuItem` | Shared with Factory Method |
| Concrete Component | `BaseMenuItem` and the 13 dishes | Object being wrapped |
| Decorator | `AddOnDecorator` (abstract, is a `MenuItem`) | Holds `wrapped_` (a `MenuItemPtr`); forwards calls |
| Shared base | `FixedPriceAddOn` (abstract, extends `AddOnDecorator`) | Adds a label and a fixed price, written once for 12 add-ons |
| Concrete Decorators | Mains & sides: `ExtraCheese` (+15), `Bacon` (+20), `ExtraSauce` (+5), `Jalapenos` (+8) · Drinks: `ExtraIce` (+2), `LemonSlice` (+3), `FreshMint` (+4) · Desserts: `WhippedCream` (+10), `ChocolateSauce` (+8), `CaramelDrizzle` (+8), `IceCreamScoop` (+20), `Sprinkles` (+5) · `LargeSize` (×1.3, mains/sides/drinks) | Add to the description and price |

Each category factory decides which add-ons fit it through `getAddOns()`, so a cheesecake is offered
dessert toppings and never bacon or jalapeños. The `AddOn` enum plus `applyTo(addOn, item)` lets the
UI say "apply this add-on" without naming decorator classes.

```cpp
class AddOnDecorator : public MenuItem {
public:
    std::string getName() const override        { return wrapped_->getName(); }
    std::string getDescription() const override { return wrapped_->getDescription(); }
    double getPrice() const override             { return wrapped_->getPrice(); }
protected:
    explicit AddOnDecorator(MenuItemPtr wrapped) : wrapped_(std::move(wrapped)) {}
    const MenuItemPtr wrapped_;
};

class FixedPriceAddOn : public AddOnDecorator {
public:
    std::string getDescription() const override { return wrapped_->getDescription() + " + " + label_; }
    double getPrice() const override             { return wrapped_->getPrice() + extraPrice_; }
    ...
};

class WhippedCream : public FixedPriceAddOn {
public:
    explicit WhippedCream(MenuItemPtr item) : FixedPriceAddOn(std::move(item), "Whipped Cream", 10.00) {}
};
// usage: std::make_shared<IceCreamScoop>(std::make_shared<WhippedCream>(cheesecake))  -> 50 + 10 + 20 = 80.00
```

### 3.4 State — Member 3

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Context | `Order` | Holds items, customer, totals and the current `OrderState`; delegates `next()` / `cancel()` |
| State | `OrderState` (interface) | `next(Order&)`, `cancel(Order&)`, `getName()`, `isFinal()` |
| Concrete States | `PlacedState`, `PreparingState`, `ReadyForPickupState`, `OutForDeliveryState`, `DeliveredState`, `CancelledState` | Each defines which transitions are legal |
| (error) | `IllegalTransition` (a `std::runtime_error`) | Thrown with a readable reason when an action is not allowed |

```
 PLACED ─next─▶ PREPARING ─next─▶ READY_FOR_PICKUP ─next─▶ OUT_FOR_DELIVERY ─next─▶ DELIVERED
   │            (kitchen)          (kitchen → driver)        (driver)                 (final)
   └─cancel─▶ CANCELLED (final)        cancel anywhere else ⇒ IllegalTransition("Cannot cancel …")
```

```cpp
void Order::next() {
    std::shared_ptr<OrderState> current = state_;   // keeps the state alive while it runs
    current->next(*this);
}
void PreparingState::next(Order& order) const {
    order.setState(std::make_shared<ReadyForPickupState>());
}
void PreparingState::cancel(Order& order) const {
    throw IllegalTransition("Cannot cancel order #" + std::to_string(order.getId())
                            + ": the kitchen is already preparing it.");
}
```

`Order::setState(...)` calls `notifyObservers()`. That one line connects **State** to **Observer**.

### 3.5 Observer — Member 4

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Subject | `OrderSubject` (interface), implemented by `Order` | `attach`, `detach`, `notifyObservers` |
| Observer | `OrderObserver` (interface) | `update(Order&)` |
| Concrete Observers | `CustomerNotifier` | Puts a message in the customer's inbox ("Your order #1003 is out for delivery!") |
| | `KitchenDisplay` | Keeps the kitchen queue: orders that are PLACED or PREPARING |
| | `DriverDispatcher` | Keeps the drivers' pickup list: READY_FOR_PICKUP or OUT_FOR_DELIVERY |
| | `SalesReport` | On DELIVERED, adds to revenue; on CANCELLED, counts it |
| | `LiveFeedObserver` (console) | Prints `[live] Order #1003 (Omar) is now PREPARING` as changes happen |
| | `GuiLiveFeed` (window) | Fills the *Live feed* panel |

`LiveFeedObserver` and `GuiLiveFeed` were added without touching `Order`, which shows the
extensibility. A new channel later (SMS, email) is one class plus `addGlobalObserver(...)`.

```cpp
void Order::setState(std::shared_ptr<OrderState> newState) {
    state_ = std::move(newState);
    notifyObservers();
}
void Order::notifyObservers() {
    std::vector<OrderObserver*> snapshot = observers_;   // an observer may detach itself
    for (OrderObserver* observer : snapshot) observer->update(*this);
}
```

Orders store plain `OrderObserver*` pointers because they do not own the observers: the four shared
ones live inside `OrderManager`, and the live-feed ones are kept alive by `OrderManager` as `shared_ptr`.

### 3.6 Strategy — Member 5

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Context | `CheckoutService` | Computes subtotal + delivery fee, then pays using the chosen strategies |
| Strategy A | `PaymentStrategy` | `PaymentResult pay(double amount)`, `getMethodName()` |
| Concrete A | `CashOnDelivery`, `CardPayment` (simulated, shows masked `**** 4242`), `WalletPayment` (checks balance) | |
| Strategy B | `DeliveryFeeStrategy` | `double calculateFee(const Order&)`, `getDescription()` |
| Concrete B | `FlatFee` (20), `DistanceBasedFee` (5/km, min 10), `FreeAboveThreshold` (free over 300, else 25) | |

```cpp
PaymentResult CheckoutService::checkout(Order& order) {
    double fee = deliveryFeeStrategy_->calculateFee(order);
    double total = order.getSubtotal() + fee;
    PaymentResult result = paymentStrategy_->pay(total);     // whichever method was chosen
    if (result.isSuccess()) {
        order.setCharges(fee, total, paymentStrategy_->getMethodName(), deliveryFeeStrategy_->getDescription());
    }
    return result;
}
```

### 3.7 Composite — Member 2

**Problem.** A customer wants to use part of their wallet balance and pay the rest in cash or by card.
Without a pattern, `CheckoutService` would need a new `if (split) { … } else { … }` branch, and every
future combination (wallet + gift card, three-way splits) would add another.

**Solution.** A split payment is itself a `PaymentStrategy` that is *made of* other `PaymentStrategy`
objects. `CheckoutService` pays it exactly like a single method, so it did not change at all.

| Role (GoF) | Class | Responsibility |
|-----------|-------|----------------|
| Component | `PaymentStrategy` | `pay(amount)`, `refund(amount)`, `getMethodName()`; shared by leaves and composite |
| Leaves | `CashOnDelivery`, `CardPayment`, `WalletPayment` | Pay (and refund) one amount in one way |
| Composite | `SplitPayment` | Holds parts: fixed shares (e.g. wallet 100.00) plus one part for the rest; pays each child; if a child fails, refunds the children already charged |
| Client | `CheckoutService` | Calls `pay(total)` without knowing whether it is a leaf or a composite |

```cpp
auto split = std::make_shared<SplitPayment>();
split->addPart(std::make_shared<WalletPayment>(customer), 100.00);   // leaf with a fixed share
split->setRest(std::make_shared<CashOnDelivery>());                   // leaf for whatever is left
checkout.setPaymentStrategy(split);                                   // the client can't tell the difference
checkout.checkout(order);   // "Paid 100.00 from wallet. New balance: 50.00. Pay 85.00 in cash to the driver."

PaymentResult SplitPayment::pay(double amount) {
    ... // plan = fixed parts, then the rest
    for (const Share& share : plan) {
        PaymentResult result = share.method->pay(share.amount);   // delegate to each child
        if (!result.isSuccess()) {
            refund(alreadyPaid);                                    // roll back the children already charged
            return PaymentResult::failure(result.getMessage());
        }
        paid_.push_back(share);
    }
    ...
}
```

`refund()` was added to `PaymentStrategy` for this rollback: the wallet gets its money back, a card
refund is simulated, and cash has nothing to refund. Because parts can be any `PaymentStrategy`, a
`SplitPayment` can even contain another `SplitPayment` (the classic Composite tree).

**Wallet top-up (card only).** `WalletTopUpService::topUp(Customer&, CardPayment&, amount)` reuses the
`CardPayment` strategy to charge the card, then credits the wallet and notifies the customer. The
"card only" rule is enforced by the parameter type: cash or the wallet cannot even be passed in, so
the compiler refuses. No new pattern is needed here; it shows the Strategy classes being reused.
Sign-up follows the same rule: a new wallet starts at 0 and can be topped up by card.

---

## 4. Folder Structure

```
src/
├── util/          Format (money, trimming, clock time)
├── core/          OrderManager (Singleton), Customer, Notification, SeedData
├── menu/          MenuItem
│   ├── items/     BaseMenuItem + 13 dishes
│   ├── factory/   MenuCategoryFactory + MainCourse/Side/Drink/DessertFactory
│   └── addons/    AddOnDecorator, FixedPriceAddOn, LargeSize, 12 toppings, AddOn
├── order/         Order, Cart, OrderSubject
│   └── state/     OrderState, the 6 states, IllegalTransition
├── notification/  OrderObserver, CustomerNotifier, KitchenDisplay, DriverDispatcher, SalesReport
├── payment/       PaymentStrategy, PaymentResult, CashOnDelivery, CardPayment, WalletPayment, CheckoutService,
│                  SplitPayment (Composite), WalletTopUpService
├── delivery/      DeliveryFeeStrategy, FlatFee, DistanceBasedFee, FreeAboveThreshold
├── console/       ConsoleApp, ConsoleUtils, the 4 role screens, LiveFeedObserver, main.cpp
└── gui/           GuiApp, GuiLiveFeed, main.cpp
```

**Design rule for low coupling:** only `console/` and `gui/` read input or draw output. The pattern
classes return data or throw exceptions, so they are built once into the `quickbite_core` library and
used unchanged by both front ends. Adding the window version needed **no change** to any pattern class.

**Memory ownership** (who deletes what):

| What | Owned by | How |
|------|----------|-----|
| Orders | `OrderManager` | `std::unique_ptr<Order>`; others get `Order&` / `Order*` |
| Menu items and decorators | whoever holds them (cart, order, decorator) | `std::shared_ptr<const MenuItem>` |
| Strategies | `CheckoutService` | `std::shared_ptr<...Strategy>` |
| Order states | `Order` | `std::shared_ptr<OrderState>` |
| Customers | the front end (`ConsoleApp` / `GuiApp`) | `std::unique_ptr<Customer>` |

There is no `new` or `delete` anywhere in `src/`.

---

## 5. Console Design

Plain ASCII box-drawing so it works in Windows Terminal, CMD, macOS Terminal and IDE consoles. ANSI
colours (green = success, yellow = live update, red = error) can be turned off with `--no-color`. On
Windows the program switches the console to UTF-8 and turns on ANSI colour support itself.

### 5.1 Main menu (role selection)

```
+======================================================+
|                  Q U I C K B I T E                   |
|           Food Ordering & Delivery System            |
+======================================================+
  1) Customer
  2) Kitchen
  3) Driver
  4) Admin / Reports
  0) Exit
  ----------------------------------------------------
  Select > _
```

### 5.2 Customer menu

```
+---------------- CUSTOMER: Ahmed ----------------------+
  1) Browse menu & add items
  2) View cart (3 items)
  3) Checkout
  4) Track my orders
  5) Notifications (2 new)        <- Observer inbox
  6) Cancel an order
  0) Back
```

### 5.3 Browse → Factory Method

```
+----------------- MENU: Main Courses ------------------+
  CODE  ITEM                               PRICE
  B1    Classic Burger                     85.00
  B2    Double Burger                     120.00
  P1    Margherita Pizza                  110.00
  P2    Pepperoni Pizza                   130.00
  S1    Chicken Shawarma                   65.00
  ----------------------------------------------------
  Enter code to add (0 = back) > B1
```

### 5.4 Customize → Decorator (loop until done)

```
+-------------- CUSTOMIZE: Classic Burger --------------+
  Current: Classic Burger + Extra Cheese  100.00
  ----------------------------------------------------
  1) Extra Cheese      +15.00
  2) Bacon             +20.00
  3) Extra Sauce       +5.00
  4) Jalapenos         +8.00
  5) Large Size        x1.30
  0) Done - add to cart
```

### 5.5 Cart & checkout → Strategy

```
+---------------------- CHECKOUT ----------------------+
  1. Classic Burger + Extra Cheese + Bacon        120.00
  2. Fries (Large)                                 39.00
  3. Soda                                          15.00
  ----------------------------------------------------
  Subtotal                                        174.00

  Delivery to 12 Nile St. (4.0 km)
  1) Flat fee 20.00                     ->    20.00
  2) By distance 5.00/km (min 10.00)    ->    20.00
  3) Free over 300.00 (else 25.00)      ->    25.00
  Delivery option > 2
  Delivery fee                                     20.00
  TOTAL                                           194.00

  Pay with:
  1) Cash on delivery
  2) Card
  3) Wallet (balance 150.00)
  4) Part from wallet, the rest by cash or card
  0) Cancel checkout
  Select > 3
  [X] Payment failed: insufficient wallet balance (150.00 available). Choose another method.
  ...
  Select > 4
  Amount to pay from the wallet (0.01 - 150.00) > 100
  Rest to pay: 94.00
  Pay the rest with:  1) Cash on delivery   2) Card
  Select > 1
  [OK] Order #1005 placed. Paid 100.00 from wallet. New balance: 50.00. Pay 94.00 in cash to the driver.
```

### 5.6 Kitchen → State (+ Observer firing)

```
+------------------- KITCHEN QUEUE --------------------+
  ID     CUSTOMER  STATUS
  #1004  Sara      PREPARING
       - Margherita Pizza + Extra Cheese (Large)
  #1005  Ahmed     PLACED
       - Classic Burger + Extra Cheese + Bacon
  ----------------------------------------------------
  1) Advance order (start preparing / mark ready)
  2) Cancel order
  0) Back
  Select > 1
  Order id > 1005
  [live] Order #1005 (Ahmed) is now PREPARING
  [OK] #1005: PLACED -> PREPARING
```

Invalid transition (the State pattern protects the rule):

```
  Select > 2
  Order id > 1004
  [X] Cannot cancel order #1004: the kitchen is already preparing it.
```

### 5.7 Driver and 5.8 Admin

The driver screen lists the orders kept by `DriverDispatcher` with address, distance, total and
payment method. The admin screen shows the `SalesReport` numbers (orders, delivered, cancelled, active,
revenue, revenue by payment method) and a table of every order.

---

## 6. Window Design (Dear ImGui)

One window, drawn again every frame (Dear ImGui is an *immediate-mode* UI: the code that draws a button
is also the code that handles its click). The look is warm and lively on purpose: a food app should feel
appetising, and every pattern should be *visible* during the presentation.

```
+--------------------------------------------------------------------------------------+
| (bag) QuickBite   Food ordering & delivery        [5 orders] [3 active] [3 cust] (moon)|  <- gradient banner
+--------------------------------------------------------------------------------------+
| (Customer) (Kitchen 2) (Driver 1) (Admin) (How it works)                                |  <- pill tabs
+-----------------------------------------------+------------------------+---------------+
| (A) Hi, Ahmed!  12 Nile St. 4 km  [Ahmed v][+New]| Your cart  2  Decorator | (o) Live feed |
| [wallet 150.00 .................... + Top up ]| (burger) Classic... x  | Observer      |
| What are you craving?  Factory Method         | (juice)  Orange...  x  | * #1005 Ahmed |
| (Main) (Sides) (Drinks) (Desserts)            | Checkout  Strategy+... |   [Placed]    |
| +--------+ +--------+ +--------+              | (o) Flat fee   20.00   | * #1004 Sara  |
| | burger | | burger | | pizza  |              | ( ) By distance 20.00  |   [Ready]     |
| | 85.00 +| |120.00 +| |110.00 +|              | [Cash][Card][Wallet]   |               |
| +--------+ +--------+ +--------+              | [Wallet + cash/card]   |               |
| Your orders  State + Observer                 |------------------------|               |
| #1005 [Placed]                         199.00 | Total          205.00  |               |
| (v)---( )---( )---( )---( )  tracker          | [ Place order . 205.00]|               |
+-----------------------------------------------+------------------------+---------------+
                                                           [ (v) Order #1005 placed! ]  <- pop-up message
```

- **Header:** an orange-to-pink gradient with the logo, live counters, and a sun/moon button for dark mode.
- **Customer tab:** a greeting card with a teal wallet strip (+ Top up, card only); category chips with
  little food pictures; dish cards with hand-drawn illustrations and a round **+** button; your orders
  with a progress tracker (Placed > Preparing > Ready > On the way > Delivered), which is the State
  pattern made visible; notifications. On the right, the cart and checkout: delivery rules as radio
  cards, payment methods as chips, a wallet slider for the split payment (Composite), and a pinned
  **Place order** button with the total.
- **Kitchen and Driver tabs:** boards with two columns each (New / Preparing, Ready / On the way). Each
  order is a ticket card with its dishes or its address, and big buttons that call `next()` / `cancel()`.
- **Admin tab:** stat cards, bar charts of revenue by payment method and orders by status, and a table
  of every order with coloured status badges.
- **How it works tab:** one card per pattern, saying which classes implement it and where to click.
- **Live feed:** filled by the `GuiLiveFeed` observer, one line per order with its latest status on a
  small timeline; a pulsing red dot shows it is live.
- **Pop-up messages:** results slide in at the bottom right (green for success, red when something is
  refused, e.g. a state's `IllegalTransition` message) and fade out after a few seconds.

The window's code lives in `src/gui/`: `Theme` (colours and the built-in Poppins font), `Widgets`
(cards, pills, gradient buttons, icons, the order tracker), `DishArt` (the food illustrations), and
`GuiApp` split over `GuiApp.cpp`, `GuiCustomerTab.cpp` and `GuiStaffTabs.cpp`. None of it is needed by the
pattern classes. Screenshots are in [docs/screenshots/](docs/screenshots/).

---

## 7. End-to-End Flow (Component Interaction)

1. Customer picks `B1` → `MainCourseFactory::orderItem("B1")` returns a `ClassicBurger` **(Factory Method)**
2. Adds cheese + bacon → `applyTo(AddOn::BACON, applyTo(AddOn::EXTRA_CHEESE, burger))` **(Decorator)**
3. Checkout → `CheckoutService` uses `DistanceBasedFee` + `CashOnDelivery` **(Strategy)**, or a
   `SplitPayment` of `WalletPayment` + `CashOnDelivery` **(Composite)** without any change to checkout
4. `OrderManager::getInstance().placeOrder(...)` stores it and attaches the observers **(Singleton)**
5. Order starts in `PlacedState`; kitchen calls `order.next()` → `PreparingState` **(State)**
6. `setState` → `notifyObservers()` → customer inbox, kitchen queue, driver list, sales report and live feed updated **(Observer)**

A UML **sequence diagram** of this flow covers the report's "Component Interaction" section.

---

## 8. "Without the Pattern" Comparison (for the Evaluation section)

| Pattern | Without it | With it |
|---------|-----------|---------|
| Factory Method | UI full of `if (code == "B1") item = std::make_shared<ClassicBurger>()…`; adding a dish edits both UIs | Add a product class + one line in its factory |
| Singleton | Each screen holds its own order list, so the kitchen can't see customer orders | One shared instance, one source of truth |
| Decorator | `BurgerWithCheese`, `BurgerWithCheeseAndBacon`, … (exponential classes) | 13 add-ons combine freely at runtime |
| State | `switch (status)` inside every method of `Order`, repeated and easy to break | Each state class owns its rules; new state = new class |
| Observer | `Order` calls `customer.notify()`, `kitchen.add()`, `report.add()` directly (tight coupling) | `Order` only knows `OrderObserver`; attach new listeners freely (the window's live feed needed no change to `Order`) |
| Strategy | `if (method == "cash") … else if (method == "card") …` inside checkout | New payment/fee rule = new class, checkout untouched (Open/Closed) |
| Composite | `if (split) { charge wallet; charge the rest; on failure undo by hand } else { … }` in checkout, repeated for every new combination | A split is just another `PaymentStrategy` made of others; any combination (even nested) works, and rollback lives in one place |

The C++ port is itself evidence for the design: the window version was added on top of the same core
library without editing any pattern class.

---

## 9. UML Class Diagrams

Final, report-ready diagrams (in C++ notation) are in [docs/uml/](docs/uml/README.md): a full class
diagram, one per pattern, and an order state machine.
