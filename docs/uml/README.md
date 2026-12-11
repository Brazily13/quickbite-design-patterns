# UML Diagrams

Ready-made images are in `png/` (for Word / Google Docs) and `svg/` (sharp at any zoom, good for slides).
The `.puml` files are the editable PlantUML sources. Edit those, never the images.
The diagrams use C++ types (`string`, `vector<…>`, `shared_ptr<…>`, `Order&`) to match the code in `src/`.

| Figure | File | Suggested caption | Report section |
|--------|------|-------------------|----------------|
| 1 | `1-full-class-diagram` | QuickBite class diagram: all packages, both front ends and their relationships | UML Class Diagram |
| 2 | `2-factory-method` | Factory Method: category factories create menu items | Pattern Components and Roles |
| 3 | `3-singleton` | Singleton: one OrderManager shared by every screen and tab | Pattern Components and Roles |
| 4 | `4-decorator` | Decorator: add-ons wrap menu items at runtime | Pattern Components and Roles |
| 5 | `5-state` | State: each order state controls next() and cancel() | Pattern Components and Roles |
| 5b | `5b-order-lifecycle` | Order lifecycle as a UML state machine | Component Interaction |
| 6 | `6-observer` | Observer: status changes notify customer, kitchen, driver and sales | Pattern Components and Roles |
| 7 | `7-strategy` | Strategy: interchangeable payment and delivery-fee rules | Pattern Components and Roles |
| 8 | `8-composite` | Composite: a split payment made of other payment methods, plus the card-only wallet top-up | Pattern Components and Roles |

Figure 1 is wide, so put it on a **landscape page** in the report.

## Notation used

| Arrow | Meaning | Example |
|-------|---------|---------|
| solid line, hollow triangle | inheritance (extends) | `ExtraCheese` → `AddOnDecorator` |
| dashed line, hollow triangle | realization (implements) | `PlacedState` → `OrderState` |
| hollow diamond | aggregation (has-a, shared) | `Order` ◇→ `OrderObserver` |
| filled diamond | composition (owns, same lifetime) | `OrderManager` ◆→ `KitchenDisplay` |
| dashed arrow | dependency / «create» | `DrinkFactory` ⇢ `Soda` |
| «interface» | C++ abstract class with only pure virtual functions | `OrderState` |
| `+` `-` `#` | public / private / protected | |
| underlined member | static | `OrderManager::getInstance()` |
| *italic* | abstract | `MenuCategoryFactory::createItem()` |

## Re-rendering after a change

- **Easiest:** paste a `.puml` file's contents into https://www.plantuml.com/plantuml. Paste `style.iuml` in place of the `!include` line.
- **VS Code / CLion / IntelliJ:** install a *PlantUML* plugin and open any `.puml` file to see a live preview.
- **Command line** (needs Java + `plantuml.jar`), run from this folder:

```bash
java -DPLANTUML_LIMIT_SIZE=16384 -jar plantuml.jar -tpng -o png *.puml
```

```bash
java -DPLANTUML_LIMIT_SIZE=16384 -jar plantuml.jar -tsvg -o svg *.puml
```
