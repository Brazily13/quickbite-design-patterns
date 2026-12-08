# QuickBite — Food Ordering & Delivery System

A Java console app for the Software Design Patterns course project. Design notes are in [DESIGN.md](DESIGN.md).
UML diagrams (full class diagram, one per pattern, and the order state machine) are in [docs/uml/](docs/uml/README.md).

Patterns used: **Factory Method, Singleton, Decorator, State, Observer, Strategy**.

![Full class diagram](docs/uml/png/1-full-class-diagram.png)

Uses plain Java 8+ with no libraries.

## Quick start (no compiling)

1. Install Java 8 or newer, if you don't have it.
2. Download **`quickbite.jar`** from the [latest release](../../releases/latest).
3. In a terminal, from the folder you saved it in:

```bash
java -jar quickbite.jar
```

## Build the JAR yourself

Needs a JDK 9 or newer. Creates `build/quickbite.jar`:

```bash
./build-jar.sh
```

## Run from source

**IntelliJ IDEA:** open the `sdp` folder → right-click `src` → *Mark Directory as → Sources Root* →
open `src/com/quickbite/Main.java` → ▶ Run.

**Terminal (macOS / Linux):**

```bash
javac -d out $(find src -name "*.java")
```

```bash
java -cp out com.quickbite.Main
```

**Windows (PowerShell):**

```powershell
javac -d out (Get-ChildItem -Recurse src -Filter *.java).FullName
java -cp out com.quickbite.Main
```

If you see codes like `[32m` instead of colors, run with `--no-color`.

## Who owns what

| Member | Pattern | Files |
|--------|---------|-------|
| 1 | Factory Method + Singleton | `menu/MenuItem`, `menu/items/*`, `menu/factory/*`, `core/OrderManager` |
| 2 | Decorator | `menu/addons/*` |
| 3 | State | `order/Order` (context part), `order/state/*` |
| 4 | Observer | `order/OrderSubject`, `notification/*`, `ui/LiveFeedObserver`, `core/Notification` |
| 5 | Strategy | `payment/*`, `delivery/*` |
| All | Console UI | `ui/*` — each member presents the screen that uses their pattern |

## Demo script (≈5 minutes, one step per member)

Seeded data: Sara has an order in the kitchen, Omar has one ready for pickup, plus one delivered
and one cancelled order. Ahmed has no orders yet (wallet 150), so the demo uses him.
You can also sign up a new customer: Customer → **+ New customer** asks for a name, address,
distance and starting wallet balance, then logs you straight in.

1. **Factory Method** — Customer → Ahmed → Browse → Main Courses → `B1`.
2. **Decorator** — add Extra Cheese, then Bacon, and watch the description and price grow. Add Fries with Large Size.
3. **Strategy** — Checkout. Compare the 3 delivery-fee options (each one's fee for this order is shown). Pay with **Wallet**: it fails for low balance, so switch to **Cash**.
4. **Singleton + Observer** — `[live]` line appears. Back → Kitchen: the new order is already in the queue (same `OrderManager`, updated by `KitchenDisplay`).
5. **State** — Kitchen: advance Ahmed's order to PREPARING, then try **Cancel**. The State pattern refuses it. Advance to READY → Driver: pick up → deliver.
6. **Observer** — Customer → Ahmed → Notifications shows every step. Admin shows updated revenue.

## Easy extensions to mention in the presentation

- New dish → one class + one `case` line in its factory.
- New add-on → one small `FixedPriceAddOn` subclass + one `AddOn` constant, then list it in `getAddOns()` of the categories where it fits.
- New payment method (e.g. Fawry) → one class implementing `PaymentStrategy`.
- SMS notifications or wallet refunds on cancel → one new `OrderObserver`.
- New lifecycle step (e.g. "Quality check") → one new state class, change one `next()`.
