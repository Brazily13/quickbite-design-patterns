# QuickBite: Design and Discussion Guide

C++17 food ordering and delivery app (window + console) · Software Design Patterns course project · Team of 5

All the pattern code is in **`src/patterns/`**, written the same way as the SET 412 labs: abstract
classes with `virtual ... = 0`, a virtual destructor, raw pointers, `new`, and `using namespace std;`.
Each pattern has its own file, and each file starts with a comment that names the lab it follows and
which class plays which role.

---

## 1. Problem and solution

**Problem.** Small restaurants take orders over the phone or WhatsApp. Orders get lost, customers keep
calling to ask "where is my order?", extras (cheese, size, sauces) are priced by hand, and every payment
method or delivery-fee rule is handled differently.

**Solution.** QuickBite has four roles (**Customer, Kitchen, Driver, Admin**) that share one order
system. Customers build orders with toppings, pay the way they choose, and get status notifications
automatically. The kitchen and drivers move each order through a fixed lifecycle, and the admin sees all
orders and the revenue.

---

## 2. Patterns, files and team members

| # | Pattern | Category | File (in `src/patterns/`) | Lab it follows |
|---|---------|----------|---------------------------|----------------|
| 1 | **Factory Method** | Creational | `FactoryMethod.h` (+ `MenuItem.h`) | Factory lab: `PizzaStore` |
| 1 | **Singleton** | Creational | `Singleton.h`, `Singleton.cpp` | Singleton lab: `uniqueInstance` + `getInstance()` |
| 2 | **Decorator** | Structural | `Decorator.h` | Decorator lab: Starbuzz Coffee |
| 2 | **Composite** | Structural | `Composite.h` | Not in the labs: written in the same style |
| 3 | **State** | Behavioural | `State.h`, `State.cpp` (+ `Order.h`) | Not in the labs: written in the same style |
| 4 | **Observer** | Behavioural | `Observer.h`, `Observer.cpp` (+ `Order.h`) | Lab 2 (Weather Station) and Lab 3 Scenario 2 (Order Status) |
| 5 | **Strategy** | Behavioural | `Strategy.h` | Lab 1 (Ducks) and Lab 3 Scenario 1 (Phone notifications) |

Other files in `src/patterns/`: `Customer.h` (wallet, cart, inbox), `Order.h/.cpp` (used by State and
Observer) and `SeedData.cpp` (the sample orders the app starts with).

Fastest way to show every pattern: run the console version and pick **5. Run the full demo**. It goes
through all seven patterns in order, like the "Run it" `main()` of each lab.

C++ note: C++ has no `interface` keyword, so, as in the labs, *interfaces* are written as abstract classes
whose functions are all pure virtual (`virtual ... = 0`) with a virtual destructor. The UML diagrams mark them «interface».

---

## 3. The patterns, one by one

### 3.1 Factory Method (`FactoryMethod.h`)

| Role | Class |
|------|-------|
| Product | `MenuItem` |
| Concrete Products | `ClassicBurger`, `DoubleBurger`, `MargheritaPizza`, `Fries`, `Soda`, `ChocolateCake`, ... (13 dishes) |
| Creator | `MenuFactory`: `orderItem()` is the fixed workflow, `createItem()` is the pure virtual factory method |
| Concrete Creators | `MainCourseFactory`, `SideFactory`, `DrinkFactory`, `DessertFactory` |

```cpp
MenuFactory* factory = new MainCourseFactory();
MenuItem* burger = factory->orderItem("B1");   // createItem() in MainCourseFactory returns new ClassicBurger()
```

Same as the lab: `orderItem()` is like `orderPizza()`, and each category is like a regional pizza store.
An unknown code returns `nullptr`, exactly like the lab's `createPizza()`.

### 3.2 Singleton (`Singleton.h`, `Singleton.cpp`)

| Part | Code |
|------|------|
| The one instance | `static OrderManager* uniqueInstance;` (set to `nullptr` in `Singleton.cpp`) |
| Nobody else can create one | the constructor is `private` |
| Global access point | `static OrderManager* getInstance()` creates it on first use (lazy, as in the lab) |

Why: the Customer, Kitchen, Driver and Admin screens must all see **the same orders**. The demo prints
`m1 == m2 ? Yes`, like the lab's `s1 == s2 ? Yes`.

### 3.3 Decorator (`Decorator.h`)

| Role | Class |
|------|-------|
| Component | `MenuItem` |
| Concrete Components | the dishes (`ClassicBurger`, ...) |
| Decorator | `ToppingDecorator`: IS-A `MenuItem` and HAS-A `MenuItem* item` |
| Concrete Decorators | `ExtraCheese`, `Bacon`, `ExtraSauce`, `Jalapenos`, `ExtraIce`, `LemonSlice`, `FreshMint`, `WhippedCream`, `ChocolateSauce`, `CaramelDrizzle`, `IceCreamScoop`, `Sprinkles`, `LargeSize` |

```cpp
MenuItem* item = new ClassicBurger();   // 85
item = new ExtraCheese(item);           // 85 + 15 = 100
item = new Bacon(item);                 // 100 + 20 = 120
item = new LargeSize(item);             // 120 * 1.30 = 156
```

Same as the lab's `Mocha`: each decorator calls the item inside it and adds its own part
(`item->getPrice() + 15.00`). `LargeSize` multiplies instead of adding, so **the wrapping order matters**.

`ToppingFactory` (bottom of the file) is only a small Simple Factory (the idiom from the Factory lab):
the screens know a topping by its name, and it creates the matching decorator.

### 3.4 Composite (`Composite.h`)

"Pay 100 from my wallet and the rest in cash" is one payment made of smaller payments.

| Role | Class |
|------|-------|
| Component | `PaymentStrategy` |
| Leaves | `CashPayment`, `CardPayment`, `WalletPayment` |
| Composite | `SplitPayment`: IS-A `PaymentStrategy` and HAS-A `vector<PaymentStrategy*>` |

`SplitPayment::pay()` asks each child to pay its share. If a child fails, the children that already
paid are refunded, so the customer never loses wallet money. Because `SplitPayment` is a
`PaymentStrategy`, `Checkout` uses it like cash or card and **did not change at all**.

### 3.5 State (`State.h`, `State.cpp`, context in `Order.h`)

```
PLACED -> PREPARING -> READY_FOR_PICKUP -> OUT_FOR_DELIVERY -> DELIVERED
  |
  +-> CANCELLED   (only while PLACED)
```

| Role | Class |
|------|-------|
| Context | `Order`: `next()` and `cancel()` just call `state->next(this)` and `state->cancel(this)` |
| State | `OrderState` |
| Concrete States | `PlacedState`, `PreparingState`, `ReadyForPickupState`, `OutForDeliveryState`, `DeliveredState`, `CancelledState` |

`Order` keeps one object of each state and a pointer `state` to the current one. A state moves the
order on with `order->setState(order->getPreparingState())`. When an action is not allowed, the state
refuses it: `throw runtime_error("Cannot cancel order #1005: the kitchen is already preparing it.")`.
The screens catch it and show the message. `Order` has **no** `if (status == ...)`.

### 3.6 Observer (`Observer.h`, `Observer.cpp`, subject in `Order.h`)

| Role | Class |
|------|-------|
| Subject | `OrderSubject`: `registerObserver`, `removeObserver`, `notifyObservers` |
| Observer | `OrderObserver`: `update(Order* order)` |
| Concrete Subject | `Order`: keeps a `vector<OrderObserver*>`; `setState()` calls `notifyObservers()` |
| Concrete Observers | `CustomerNotifier` (inbox), `KitchenDisplay` (kitchen queue), `DriverDispatcher` (driver list), `SalesReport` (admin numbers), plus `LiveFeed` (console `main.cpp`) and `GuiLiveFeed` (window) |

Same as Lab 3 Scenario 2, except `update()` receives the whole `Order*` instead of only the status
string, because the observers also need the id, the customer and the total.
`OrderManager::placeOrder()` registers the observers on every new order. `LiveFeed` and `GuiLiveFeed`
were added later **without changing `Order`** (the "add SMS" slide of Lab 3).

### 3.7 Strategy (`Strategy.h`)

Two families of interchangeable algorithms:

| Role | Payment | Delivery fee |
|------|---------|--------------|
| Strategy | `PaymentStrategy` | `DeliveryFeeStrategy` |
| Concrete Strategies | `CashPayment`, `CardPayment`, `WalletPayment` (and `SplitPayment`) | `FlatFee`, `DistanceFee`, `FreeDeliveryOver` |
| Context | `Checkout` | `Checkout` |

`Checkout` HAS-A strategy of each kind and swaps them with `setPaymentStrategy()` and
`setDeliveryFeeStrategy()`, like `Phone::setNotificationBehavior()` in Lab 3. `Checkout` never asks
"is this cash or card?". `WalletTopUp` (bottom of the file) reuses `CardPayment`: it takes a
`CardPayment*`, so only a card can add money to the wallet.

---

## 4. End-to-end flow (one order)

1. The customer picks `B1`: `MainCourseFactory::orderItem("B1")` returns a `ClassicBurger` **(Factory Method)**.
2. Adds cheese and bacon: `new Bacon(new ExtraCheese(burger))` **(Decorator)**.
3. Checkout with `DistanceFee` and `CashPayment` **(Strategy)**, or a `SplitPayment` of
   wallet + cash **(Composite)**, with no change to `Checkout`.
4. `OrderManager::getInstance()->placeOrder(order)` stores it and registers the observers **(Singleton)**.
5. The order starts in `PlacedState`. The kitchen calls `order->next()`, and it moves to `PreparingState` **(State)**.
6. `setState()` calls `notifyObservers()`: the inbox, kitchen queue, driver list, sales report and
   live feed all update by themselves **(Observer)**.

---

## 5. "Without the pattern" comparison

| Pattern | Without it | With it |
|---------|------------|---------|
| Factory Method | Screens full of `if (code == "B1") item = new ClassicBurger(); ...` | Add a dish class + one line in its factory |
| Singleton | Each screen has its own order list, so the kitchen can't see customer orders | One shared `OrderManager` |
| Decorator | `BurgerWithCheese`, `BurgerWithCheeseAndBacon`, ... (class explosion) | 13 toppings combine freely at runtime |
| Composite | `if (split) { charge wallet; charge the rest; undo by hand on failure }` inside checkout | A split is just another `PaymentStrategy` |
| State | `if (status == "PLACED") ... else if ...` inside every method of `Order` | Each state class owns its rules; a new step = a new class |
| Observer | `Order` calls the customer, kitchen, driver and report directly | `Order` only knows `OrderObserver`; new listeners need no change |
| Strategy | `if (method == "cash") ... else if (method == "card") ...` inside checkout | A new payment or fee rule = a new class (Open-Closed Principle) |

---

## 6. Questions you may be asked

**Why `virtual ~MenuItem() = default;`?** So deleting a `MenuItem*` that points to a `ClassicBurger` or
a decorator runs the right destructor (same answer as the Observer lab MCQ).

**Is `MenuFactory` a Simple Factory or the Factory Method?** Factory Method: `createItem()` is pure
virtual and each subclass decides the dish. `ToppingFactory` is the Simple Factory idiom.

**Why is the `OrderManager` constructor private?** So `OrderManager m;` does not compile, and the only
way to get it is `getInstance()`.

**Decorator vs Composite?** Both hold objects of their own type. A decorator wraps **one** item to add
behaviour; a composite holds **many** children and treats the group like one.

**Strategy vs State?** Both delegate to an object behind an interface. In Strategy the **client chooses**
the object (the payment method). In State the **states switch themselves** (`PlacedState` moves the
order to `PreparingState`).

**Strategy vs Observer?** Strategy swaps **one** behaviour; Observer **notifies many** objects when
the state changes (Lab 3 wrap-up slide).

**How do you add something new?**
- New dish: one class in `FactoryMethod.h` + one `else if` in its factory's `createItem()`.
- New topping: one decorator class in `Decorator.h` + one line in `ToppingFactory`, then list it in the
  categories' `getToppings()`.
- New payment method (e.g. Fawry): one class that extends `PaymentStrategy`. It also works inside a split payment.
- New notification (e.g. SMS): one `OrderObserver` class + one `registerObserver` call.
- New lifecycle step (e.g. "Quality check"): one `OrderState` class, and change one `next()`.

---

## 7. UML class diagrams

PlantUML sources and images are in [docs/uml/](docs/uml/README.md).

> **Note:** the diagrams were drawn for the earlier, larger version of the code. The roles are the
> same, but some class names changed: `MenuCategoryFactory` -> `MenuFactory`, `AddOnDecorator` ->
> `ToppingDecorator`, `CheckoutService` -> `Checkout`, `CashOnDelivery` -> `CashPayment`,
> `DistanceBasedFee` -> `DistanceFee`, `FreeAboveThreshold` -> `FreeDeliveryOver`,
> `WalletTopUpService` -> `WalletTopUp`, and `attach`/`detach` -> `registerObserver`/`removeObserver`.
