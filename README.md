# QuickBite — Food Ordering & Delivery System

A C++17 application for the Software Design Patterns course project. It comes in two versions that
share the same pattern code:

- **Window version** (`quickbite_gui`), built with [Dear ImGui](https://github.com/ocornut/imgui):
  a warm, colourful app with dish illustrations, an order tracker, Kitchen and Driver boards, an Admin
  dashboard, a live feed and a dark mode.
- **Console version** (`quickbite`), with numbered text menus and a **full demo** of every pattern
  (option 5, or run `quickbite --demo`).

Patterns used: **Factory Method, Singleton, Decorator, Composite, State, Observer, Strategy**.
All the pattern code is in [`src/patterns/`](src/patterns/), one file per pattern, written in the same
simple style as the SET 412 labs. [DESIGN.md](DESIGN.md) is the discussion guide: which lab each pattern
follows, which class plays which role, and likely questions. UML diagrams (a full class diagram, one per pattern, and
the order state machine) are in [docs/uml/](docs/uml/README.md).

![QuickBite window: menu, cart and checkout](docs/screenshots/1-customer.png)

![QuickBite kitchen board in dark mode](docs/screenshots/3-kitchen-dark.png)

More screenshots are in [docs/screenshots/](docs/screenshots/).

**Contents:** [Run on Windows](#run-on-windows) · [Run on macOS / Linux](#run-on-macos) ·
[VS Code](#vs-code-any-system) · [Paying and the wallet](#paying-and-the-wallet) ·
[Project layout](#project-layout) · [Who owns what](#who-owns-what) · [Demo script](#demo-script-window-version-about-6-minutes)

---

## Run on Windows

Follow the steps in order. You only do Steps 1 and 2 once; after that, running the app is Step 4.

### Step 1: Install Visual Studio 2022 (once, about 30 minutes)

1. Open <https://visualstudio.microsoft.com/downloads/> and click **Free download** under **Community 2022**.
2. Open the downloaded file (`VisualStudioSetup.exe`) and click **Continue**.
3. On the **Workloads** tab, tick **Desktop development with C++**.
   - On the right, under *Installation details*, make sure **C++ CMake tools for Windows** is ticked.
     It is ticked by default.
4. Click **Install** (bottom right). It downloads several GB, so use a good connection.
5. When it finishes, restart the PC if it asks you to.

That is everything. The two libraries the window needs (Dear ImGui and GLFW) and the font are already
inside the project, so there is nothing else to install.

### Step 2: Download QuickBite (once)

The repository is private, so the owner must add you first: on GitHub, **Settings → Collaborators → Add people**.
Then:

1. Sign in to GitHub and open <https://github.com/Brazily13/quickbite-design-patterns>.
2. Click the green **<> Code** button, then **Download ZIP**.
3. Open your **Downloads** folder, right-click `quickbite-design-patterns-main.zip`, choose
   **Extract All…**, pick a place such as **Documents**, and click **Extract**.

You now have a folder called `quickbite-design-patterns-main` that contains `CMakeLists.txt`.

### Step 3: Open the project in Visual Studio

1. Start **Visual Studio 2022**.
2. In the start window, click **Open a local folder** (on the right).
3. Select the `quickbite-design-patterns-main` folder (the one with `CMakeLists.txt` inside) and click
   **Select Folder**.
4. Wait. Visual Studio reads the project with CMake. Watch the **Output** panel at the bottom: it is
   ready when it says **CMake generation finished**. The first time takes about a minute.

### Step 4: Run the window version

1. In the toolbar at the top, find the dropdown next to the green ▶ button (it says *Select Startup Item*).
2. Choose **quickbite_gui.exe**.
3. Press **Ctrl+F5** (*Debug → Start Without Debugging*).
4. The first time, Visual Studio compiles everything (one or two minutes, progress in the **Output** panel).
   Then the QuickBite window opens.

To close it, close the window. To run it again later, just press **Ctrl+F5** again: Visual Studio only
recompiles what changed.

### Step 5: Run the console version (optional)

1. In the same dropdown, choose **quickbite.exe**.
2. Press **Ctrl+F5**. A black console window opens. Type the number of a menu option and press **Enter**.

### Other ways to run it on Windows

**VS Code.** Besides Step 1 (Visual Studio 2022, or the smaller *Build Tools for Visual Studio 2022*, with
the C++ workload), install **CMake** from <https://cmake.org/download/> and tick **Add CMake to the system
PATH**. Open the folder in VS Code, install the recommended extensions when asked (*C/C++* and *CMake Tools*),
open **Run and Debug** (Ctrl+Shift+D), choose **QuickBite: window version (Windows)**, and press **F5**.

**Command line.** Open **Developer PowerShell for VS 2022** from the Start menu, go to the project folder,
and run:

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\bin\quickbite_gui.exe
```

The console version is `.\build\bin\quickbite.exe`. These `.exe` files carry their own C++ runtime and
font, so you can copy them to another Windows PC (for example a lab PC) and double-click them there.

### Windows troubleshooting

| Problem | Fix |
|---------|-----|
| *Open a local folder* is missing | It is on Visual Studio's start window. If you're past it, use **File → Open → Folder…**. |
| The ▶ dropdown has no `quickbite_gui.exe` | CMake hasn't finished. Wait for *CMake generation finished* in **Output**, or use **Project → Delete Cache and Reconfigure**. |
| *No CMAKE_CXX_COMPILER could be found* or *could not find any instance of Visual Studio* | Open the **Visual Studio Installer**, click **Modify**, and tick **Desktop development with C++**. |
| `'cmake' is not recognized` (command line) | Use **Developer PowerShell for VS 2022**, or reinstall CMake with *Add to PATH* ticked. |
| The window version prints *Could not open a window* | Update the graphics driver. In a virtual machine, turn on 3D acceleration. The console version always works. |
| *Windows protected your PC* when opening an `.exe` copied from another PC | Click **More info → Run anyway**. |

Every push to GitHub is built and tested on Windows and Linux by GitHub Actions (the **Actions** tab).

---

## Run on macOS

Install the compiler with `xcode-select --install` and CMake from [cmake.org](https://cmake.org/download/). Then:

```bash
cmake -S . -B build
```

```bash
cmake --build build -j 8
```

```bash
./build/bin/quickbite_gui
```

```bash
./build/bin/quickbite
```

### Linux (Ubuntu / Debian)

```bash
sudo apt install build-essential cmake libgl1-mesa-dev xorg-dev libwayland-dev libxkbcommon-dev wayland-protocols
```

Then use the same `cmake` commands as on macOS.

## VS Code (any system)

**File → Open Folder…** and pick this folder. Install the two recommended extensions if VS Code asks
(*C/C++* and *CMake Tools*). CMake must be installed (see your system above). Then, any of these:

- **F5 (Run and Debug):** pick **QuickBite: window version** or **QuickBite: console version** in the
  Run and Debug dropdown (on Windows, the entries ending in *(Windows)*). The first run builds everything,
  which takes about a minute. Breakpoints work. On macOS the console version opens in a separate
  Terminal window, and the first time macOS asks to let VS Code control Terminal.
- **Without the debugger:** **Terminal → Run Task… → QuickBite: run window version** or
  **QuickBite: run console version**. The console version runs in VS Code's terminal panel: type
  your choices there.
- **▷ (Code Runner, macOS/Linux):** builds the whole project, then runs the console version if the open
  file is in `src/console/`, otherwise the window version. Other single `.cpp` files run on their own as usual.
- **Cmd/Ctrl+Shift+B** builds only. **Terminal → Run Task… → QuickBite: run console tests** runs the tests.

Programs are built into `build/bin/`. The settings, tasks and launch configurations are in `.vscode/`.
**CLion** also opens the folder as a CMake project directly.

To skip the window version and its OpenGL dependency, configure with `-DQUICKBITE_BUILD_GUI=OFF`.

---

## Paying and the wallet

| Method | How it works |
|--------|--------------|
| Cash on delivery | Pay the driver. |
| Card | Simulated: any 16-digit number works, e.g. `4242 4242 4242 4242`. |
| Wallet | Paid from the customer's wallet balance. Fails if the balance is too low. |
| **Wallet + cash/card** | Choose how much to take from the wallet; the rest is paid in cash or by card. If the card part fails, the wallet part is given back automatically. (**Composite** pattern) |

**Wallet top-up is by card only** (`WalletTopUp` takes a `CardPayment*`). In the window, tap
**+ Top up** in the wallet strip; in the console, it is option 7 of the customer menu. A top-up is 10.00 to 5,000.00 and the customer gets a
notification. New customers start with an empty wallet and can top it up by card when they sign up.

---

## Project layout

```
CMakeLists.txt
src/
├── patterns/      THE PATTERNS, one file each (start here)
│   ├── MenuItem.h          Product / Component shared by Factory Method and Decorator
│   ├── FactoryMethod.h     MenuFactory + 4 category factories + 13 dishes
│   ├── Decorator.h         ToppingDecorator + 13 toppings (+ ToppingFactory helper)
│   ├── Singleton.h/.cpp    OrderManager
│   ├── State.h/.cpp        OrderState + 6 states
│   ├── Observer.h/.cpp     OrderObserver, OrderSubject + 4 observers
│   ├── Strategy.h          PaymentStrategy + 3, DeliveryFeeStrategy + 3, Checkout, WalletTopUp
│   ├── Composite.h         SplitPayment
│   ├── Order.h/.cpp        Order: State context + Observer subject
│   ├── Customer.h          wallet, cart, inbox
│   └── SeedData.h/.cpp     the sample customers and orders
├── util/          Format: money, trimming, clock time
├── console/       main.cpp (menus + LiveFeed observer), Demo.cpp (the full pattern demo)
└── gui/           the window: GuiApp (3 files), Theme, Widgets, DishArt, GuiLiveFeed + main.cpp
tests/             recorded console sessions + run-console-tests.sh
third_party/       Dear ImGui 1.93.1 (MIT), GLFW 3.5.1 (zlib) and the Poppins font (OFL), with their licences
docs/              UML diagrams and screenshots
```

`src/patterns/` and `src/util/` are built into one library, `quickbite_core`, which does no input or
output. Both front ends use it unchanged.

## Who owns what

| Member | Pattern | Files (in `src/patterns/`) |
|--------|---------|----------------------------|
| 1 | Factory Method + Singleton | `MenuItem.h`, `FactoryMethod.h`, `Singleton.h/.cpp` |
| 2 | Decorator + Composite | `Decorator.h`, `Composite.h` |
| 3 | State | `State.h/.cpp`, `Order.h/.cpp` (context part) |
| 4 | Observer | `Observer.h/.cpp`, `Order.h/.cpp` (subject part), `LiveFeed` in `console/main.cpp`, `gui/GuiLiveFeed.*` |
| 5 | Strategy | `Strategy.h` |
| All | User interface | `console/*` and `gui/*`: each member presents the part that uses their pattern |

## Demo script (window version, about 6 minutes)

Seeded data: Sara has an order in the kitchen and Omar has one waiting for a driver, plus one delivered
and one cancelled order. Ahmed has no orders yet (wallet 150), so the demo uses him. The
**How it works** tab lists where each pattern appears, which helps during the presentation.

1. **Factory Method.** In the Customer tab, pick the *Main Courses* chip and tap the round **+** on Classic Burger.
2. **Decorator.** In the *Make it yours* dialog, tap **+ Extra Cheese**, **+ Bacon** and **+ Large Size**. The
   price and the *decorator chain* update with every tap. Tap **Add to cart**.
3. **Strategy.** In the cart panel, switch between the three delivery rules and watch the total change.
   Choose **Wallet** and tap **Place order**: the total is more than Ahmed's 150, so it is refused.
4. **Composite.** Choose **Wallet + cash/card**. Drag the slider to choose how much comes from the wallet,
   pick **Card** for the rest, type `1234`, and tap **Place order**: the card fails and the pop-up message
   shows the wallet part being given back. Switch the rest to **Cash** and place the order; *Your orders*
   shows it paid by "Wallet + Cash". Then tap **+ Top up** in the wallet strip and add 100 with card
   `4242 4242 4242 4242`.
5. **Singleton + Observer.** The order appears in the Live feed. Open the **Kitchen** tab: the order is
   already on the board (same `OrderManager`, list kept by `KitchenDisplay`).
6. **State.** Tap **Start preparing**, then **Cancel** on that ticket: the state refuses, and the red
   pop-up says why. Tap **Mark ready**. In the **Driver** tab, tap **Pick up**, then **Mark delivered**.
   Back in the Customer tab, the order's tracker has moved all the way to *Delivered*.
7. **Observer.** Notifications shows every step, including the top-up. **Admin** shows the new revenue
   in the charts.

Tip: the moon button in the header switches to dark mode.

**+ New customer** (in the greeting card) signs up a new customer and selects them straight away.
The console version runs the same demo through its numbered menus.

## Easy extensions to mention in the presentation

- New dish: one small class in `FactoryMethod.h` and one `else if` in its factory's `createItem()`.
- New topping: one decorator class in `Decorator.h`, one line in `ToppingFactory`, then list it in
  `getToppings()` of the categories where it fits.
- New payment method (e.g. Fawry): one class that extends `PaymentStrategy`. It can be used on its own
  or as a part of a split payment straight away.
- Split three ways (wallet + gift card + cash): add one more part to the `SplitPayment`; nothing else changes.
- SMS notifications, or a wallet refund on cancel: one new `OrderObserver`.
- New lifecycle step (e.g. "Quality check"): one new state class, and change one `next()`.
- New front end (e.g. a web page): reuse `quickbite_core` as it is, like the window version does.

## Tests

`tests/run-console-tests.sh` (or the VS Code task *QuickBite: run console tests*) plays four recorded
console sessions and checks the output line by line: the full demo, an order through kitchen, driver
and admin, a card top-up with split payments (including a failed card part that refunds the wallet),
and a new customer with invalid input.
