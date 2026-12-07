# Store Inventory and Multi-Batch Checkout System

<div align="center">

**English** | [繁體中文](README.zh-TW.md)

</div>

A command-line store management system implemented in C. It manages products, inventory batches, shopping carts, promotions, checkout, and cumulative financial data. The program is divided into modules by responsibility, so product inventory, shopping carts, and financial data are managed by their respective modules.

## 0. Basic Information

| Item | Details |
| --- | --- |
| Name | YUSHI HUANG |
| Student ID | 115550009 |
| GitHub Repository URL | https://github.com/yoshi-huang/Intro_to_CS_final_project.git |
| Development Environment | Development is performed remotely using WSL or Linux SSH; see the tables below for details. |
| AI Usage | Yes. (word processing) |

The following are records of the two development environments:

| Category | Item | Name / Version |
|:---|:---|---:|
| Hardware | Model | ASUS TUF Gaming A14 FA401WU_FA401WU |
| | Processor | AMD Ryzen AI 9 HX 370 w/ Radeon 890M |
| | Memory | 16.0 GB RAM |
| | Storage | 1TB SSD |
| Software | Operating System | Windows 11 (WSL): Debian GNU/Linux 13 (trixie) |
| | IDE | Visual Studio Code 1.149.0 |
| | Development Language / Compiler | gcc (Debian 14.2.0-19) 14.2.0 |

| Category | Item | Name / Version |
|:---|:---|---:|
| Hardware | Model | HP Laptop 14-ep0xxx |
| | Processor | 13th Gen Intel(R) Core(TM) i7-1360P |
| | Memory | 14.0 GB RAM |
| | Storage | 1TB SSD |
| Software | Operating System | Ubuntu 26.04.1 LTS |
| | IDE | Visual Studio Code 1.149.0 |
| | Development Language / Compiler | gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0 |

## 1. Build and Run

From the project root directory in a Linux / WSL environment, run:

```sh
make
./inventory
```

On Windows, use `mingw32-make` to build the project, then run the generated `inventory.exe`. The program reads commands line by line from standard input. Enter `QUIT` to exit.

## 2. Project Overview and Metadata

```text
.
├── assets/
│   ├── commands/       # Illustrations of command operations
│   ├── modules/        # Module design sketches
│   ├── GanttChart.jpg
│   └── GitGraph.png
├── README.md
├── README.zh-TW.md
├── report.pdf
├── Makefile            # Build configuration
├── main.c              # Command-line program entry point
├── checker.c           # Test-checking program
├── src/
│   ├── checkout.c
│   ├── SL/              # Save / Load
│   ├── carts/           # Shopping carts and related operations
│   ├── finance/         # Financial statistics and reports
│   ├── promotion/       # Promotion rules
│   └── storage/         # Products and inventory batches
└── tests/               # P, U, X, B, and I test data
```

### Code Statistics

The `wc` command was used to count `.c` and `.h` files, excluding `checker.c`.

#### Overall Statistics

| Value | Metric |
| ---: | --- |
| **1,410** | Lines of code |
| **3,836** | Words |
| **34,621** | Characters |

- `.c` files: 9; `.h` files: 9; 18 files in total.

#### File Statistics by Module

| Module | File | Lines |
| --- | --- | ---: |
| Main | `main.c` | 143 |
| Storage | `operations.h` | 26 |
| | `storage.h` | 80 |
| | `operations.c` | 178 |
| | `storage.c` | 167 |
| Promotion | `operations.h` | 15 |
| | `operations.c` | 14 |
| | `promotion.h` | 13 |
| Carts | `operations.h` | 18 |
| | `carts.c` | 230 |
| | `operations.c` | 72 |
| | `carts.h` | 87 |
| Finance | `operations.h` | 9 |
| | `operations.c` | 34 |
| | `finance.h` | 12 |
| Finance / Checkout | `checkout.c` | 154 |
| SL | `operations.h` | 15 |
| | `operations.c` | 143 |

#### Distribution of Lines of Code

```mermaid
xychart-beta
    title "Lines of Code by Module"
    x-axis ["Main", "SL", "Carts", "Storage", "Promotion", "Checkout", "Finance"]
    y-axis "Lines of Code" 0 --> 500
    bar [143, 158, 407, 451, 42, 154, 55]
```

- Storage has the largest amount of code, with 425 lines.
- Carts has the second-largest amount, with 407 lines.
- Storage and Carts contain 832 lines combined, accounting for approximately 59% of the entire project.
- Promotion is the smallest module, with 42 lines.

## 3. Key Logic and Modules

The program is divided according to which module manages each type of data. Modules interact through function interfaces. The checkout process is coordinated by the shopping cart module, which works with inventory, promotions, and finance. SL handles state files in a centralized manner.

```mermaid
flowchart TD
    Main["main.c<br/>Command-Line Entry Point"]

    Main --> command

    subgraph command[" "]
        Storage["Storage<br/>Products and Inventory"]
        Promotion["Promotion<br/>Promotion Rules"]
        Finance["Finance<br/>Reports and Financial Management"]
        Checkout["Finance/checkout<br/>Checkout Transactions"]
        Carts["Carts<br/>Shopping Cart Management"]
        SL["SL<br/>Save and Load"]

        %% Save and load dependencies
        Storage <-->|Save / Restore| SL
        Finance <-->|Save / Restore| SL
        Promotion <-->|Save / Restore| SL

        %% Shopping cart and checkout dependencies
        Checkout -->|Accumulate Transaction Amount| Finance
        Checkout -->|Product Lookup, FIFO Inventory Deduction| Storage
        Checkout -->|Discount Validation and Application| Promotion
        Checkout -->|Read Shopping Cart Contents| Carts
    end
```

### Command Entry Point: `main.c`

`main()` initializes Storage, CartList, Promotion, and Finance. It then reads commands and their arguments and dispatches them to the corresponding modules.

```mermaid
flowchart TD
    Start([Start]) --> Init[Initialize module states]
    Init --> Read[Read command and arguments]
    Read <-->|Products / Inventory| S[Storage operations]
    Read <-->|Promotions| P[Promotion operations]
    Read <-->|Shopping carts / Checkout| C[Carts operations]
    Read <-->|Reports| F[Finance operations]
    Read <-->|Save / Load| SL[SL operations]
    Read -->|QUIT| Free[Free allocated memory]
    Free --> End([Exit])
```

- `QUIT` frees the dynamically allocated data in Storage and CartList, then terminates the program.

### Storage: Products and Inventory

**Files:** `src/storage/storage.h`, `storage.c`, `operations.h`, and `operations.c`

Storage maintains a Product list sorted by PID. Each Product stores its name, selling price, total inventory quantity, and a linked list of Batches.

![Storage module design sketch](assets/modules/feature_storage.png)

- Batches are linked in the order in which inventory is received. `popStock()` (see `checkout`) retrieves one item from the oldest batch. A batch is removed when its quantity reaches zero.
- `Item` represents the data for an individual item retrieved from inventory. `destroyStorage()` frees all products and their remaining batches.

    ```c
    typedef struct Item {
        char pid[16];
        char name[32];
        int price;
        int bid;
        int cost;
    } Item;
    ```

- `parseStockLine()` in `IMPORT` splits each line using `###`, `@@@`, and `&&&` as delimiters, allowing product names to contain spaces. A new PID creates a new product. If the PID already exists, the existing product is reused and a new batch is appended.
- `PRICE` sets the unit selling price; `AUTO` calculates the selling price based on the cost of the oldest current batch; `QUERY` displays product information and its batches; and `PULL` removes a specified quantity of inventory.

<!--
![IMPORT](assets/commands/import.png) ![PRICE](assets/commands/price.png) ![AUTO](assets/commands/auto.png) ![QUERY](assets/commands/query.png)
-->

```mermaid
flowchart LR
    Storage["Storage<br/>head / tail / count"] --> ProductA["Product A<br/>pid, name, price, stock"]
    ProductA --> Batch1["Batch #1<br/>qty, cost"] --> Batch2["Batch #2<br/>qty, cost"] --> More["...newer batches"]
    Storage --> ProductB["Product B<br/>sorted by PID"]
    Pop["popStock()"] -->|"Retrieve one item from the oldest batch (FIFO)"| Batch1
```

### Promotion: Discounts

**Files:** `src/promotion/promotion.h`, `operations.h`, and `operations.c`

Promotion stores the qualifying product A, the required quantity threshold, the discounted product B, and the discount percentage.

![Promotion module design sketch](assets/modules/feature_promotion.png)

- `PROMO` defines a promotion rule. During checkout, if the quantity of product A in the cart meets the threshold, the discount is applied to product B.
- Keeping promotions in a separate module allows both checkout and SL to access and work with the same promotion state.

<!--
![PROMO](assets/commands/promo.png)
-->

### Carts: Shopping Carts

**Files:** `src/carts/carts.h`, `carts.c`, `operations.h`, and `operations.c`

CartList maintains a list of shopping carts. Each Cart is identified by a CID and contains a CartItem list sorted by PID, with each item recording a quantity.

![Carts module design sketch](assets/modules/feature_carts.png)

- `CART` creates a shopping cart.
- `ADD` and `REMOVE` increase or decrease product quantities.
- `REVIEW` displays the contents of a shopping cart.
- `destroyCartList()` frees the carts and their items.

<!--
![CART](assets/commands/cart.png) ![ADD](assets/commands/add.png) ![REMOVE](assets/commands/remove.png) ![REVIEW](assets/commands/review.png)
-->

```mermaid
flowchart LR
    List["CartList<br/>head / tail / count"] --> CartA["Cart A<br/>cid"]
    CartA --> ItemA["CartItem A<br/>pid, qty"] --> ItemB["CartItem B<br/>pid, qty"]
    List --> CartB["Cart B<br/>cid"]
```

### Finance: Inventory Reports and Cumulative Financial Data

**Files:** `src/finance/finance.h`, `operations.h`, `operations.c`, and `src/checkout.c`

Finance accumulates Revenue, COGS, and Gift Cost.

![Finance module design sketch](assets/modules/feature_finance.png)

- `REPORT` reads the batch costs of inventory remaining in Storage, outputs the inventory value of each product, and calculates:

    ```text
    Profit = Revenue − COGS − Gift Cost
    ```

    Checkout passes the transaction results to Finance. Reports do not directly modify inventory.

<!--
<img src="assets/commands/report.png" width="30%" alt="REPORT">
-->

#### Finance / Checkout: Transactions

![CHECKOUT](assets/commands/checkout.png)

- Checkout first verifies that the shopping cart exists and is not empty, then checks each item for a valid product, selling price, and available inventory.
- Only after all checks pass does the program print the receipt, calculate discounts, and deduct inventory using FIFO.
- For every NT$1,000 spent, the system grants a gift allocation according to the rules. The gift is selected from products that have a selling price and available inventory: the eligible product with the lowest unit gross profit is chosen.
- Finally, Finance is updated and `removeCart()` removes the checked-out shopping cart.

```mermaid
flowchart TD
    Begin["CHECKOUT <cid>"] --> Exists{Does the cart exist and contain items?}
    Exists -->|No| Error[Print an error and return]
    Exists -->|Yes| Validate[Validate products, prices, and inventory]
    Validate --> Valid{Are all items valid?}
    Valid -->|No| Error
    Valid -->|Yes| Price[Calculate selling prices and promotional discounts]
    Price --> FIFO[Deduct products from Storage using FIFO]
    FIFO --> Gift[Calculate gift allocations and deduct gift inventory]
    Gift --> Finance[Update revenue, COGS, and gift cost]
    Finance --> Remove[Remove the checked-out cart]
```

- Each operation's module checks for and prints its own error messages.
    > Shopping cart commands first validate the Cart, then check the products. `CHECKOUT` validates in this order: cart, products, prices, and inventory.

### SL: SAVE / LOAD State Persistence

**Files:** `src/SL/operations.h` and `operations.c`

SL does not have a separate design sketch. The flowchart below illustrates its operation.

- `SAVE` stores the next batch ID, products and their names, promotion settings, cumulative financial values, and batches. Shopping carts are not included in the state file.
- `LOAD` rebuilds the products, FIFO batch order, promotion settings, and financial data after successfully opening a file. If the file cannot be opened, the program prints `ERR FILE_OPEN` and returns without clearing the existing state.

```mermaid
flowchart LR
    Save["SAVE"] --> File["State file<br/>NEXT_BATCH / PRODUCTS / PROMO / TOTALS / BATCHES"]
    File --> Load["LOAD"]
    Save --> Storage["Storage: products and batches"]
    Save --> Promo["Promotion rules"]
    Save --> Finance["Finance totals"]
    Storage --> Load
    Promo --> Load
    Finance --> Load
```

## 4. Development Process

During development, the features and modules were refined through phased planning and Git commits. The following figures show the project schedule and version history.

![Development schedule](assets/GanttChart.jpg)

![Git commit history](assets/GitGraph.png)

## 5. Testing

The `tests/` directory currently contains five test groups, with a total of 60 test cases:

| Test Group | Scope | Number of Tests |
| --- | --- | ---: |
| `P01`–`P10` | The 10 tests provided initially | 10 |
| `U01`–`U10` | Individual commands or features | 10 |
| `X01`–`X20` | Cross-feature operations involving multiple dependent functions | 20 |
| `B01`–`B10` | Boundary conditions | 10 |
| `I01`–`I10` | Integrated scenarios involving multiple operations and state saving/loading | 10 |

Each test directory contains the input, expected output, and required data files. Some tests also include the expected state file generated by the program. `checker.c` is a test-checking program and is not part of the build source for `inventory`.

The examples below preserve representative scenarios from each test group as documented in the development records. Detailed test cases are presented in this section.

### Provided Tests P01–P10

`P01` – `P10` were used as stage tests while features were gradually added during development; they are not a single comprehensive test suite. After each stage was completed, the corresponding tests in the table below were used to verify the features covered by that stage.

| Stage | Implementation | Corresponding Tests |
| --- | --- | --- |
| 1 | `IMPORT`, `PRICE`, `QUERY`, `REPORT`, `QUIT` | P02 |
| 2 | `CART`, `ADD`, and `CHECKOUT` (outputs `GIFT none` before the gift feature is implemented) | P03, P04, P10 |
| 3 | `PROMO` | P05 |
| 4 | Gifts | P06 |
| 5 | `SAVE`, `LOAD` | P01, P07, P08 |
| 6 | All error messages | P09 |

### Unit Tests U01–U10

Unit tests target individual features.  
`U01` verifies `IMPORT` and `QUERY` (with more granular coverage than the P tests):

```text
Input:
IMPORT stock.txt
QUERY A
QUIT

Expected output:
OK IMPORT 3
QUERY A Alpha price=none stock=20
  #1 qty=20 cost=4
BYE
```

### Cross-Feature Tests X01–X20

Cross-feature tests verify that dependent commands work together.  
`X08` tests cooperation between the SL and Storage modules:

```text
Input:
IMPORT stock.txt
PRICE A 10
SAVE one.txt
PRICE A 20
LOAD one.txt
QUERY A
QUIT

Expected output:
OK IMPORT 3
OK PRICE A 10
OK SAVE
OK PRICE A 20
OK LOAD
QUERY A Alpha price=10 stock=20
  #1 qty=20 cost=4
BYE
```

### Integration Tests I01–I10

Integration tests cover multiple operations and module interactions.  
`I10` the program performs checkout and saves the state, then restarts and loads that state before checking the query and report results.

Input for the first run:

```text
Input:
IMPORT stock.txt
PRICE A 200
PRICE B 100
CART c
ADD c A 4
ADD c B 4
CHECKOUT c
REPORT
SAVE end.txt
QUIT
```

Generated `end.txt`:

```text
NEXT_BATCH 4
PRODUCTS 3
A 200
Alpha
B 100
Beta
C -1
Gamma
PROMO 0
TOTALS 1200 28 3
BATCHES 3
A 1 16 4
B 2 5 3
C 3 8 2
```

Input and expected output for the second run:

```text
Input:
LOAD end.txt
QUERY A
REPORT
QUIT

Expected output:
OK LOAD
QUERY A Alpha price=200 stock=16
  #1 qty=16 cost=4
REPORT
  A stock=16 value=64
  B stock=5 value=15
  C stock=8 value=16
REVENUE 1200
COGS 28
GIFTCOST 3
PROFIT 1169
BYE
```

### Boundary Tests B01–B10

Boundary tests check whether edge-case data causes incorrect calculations or unexpected program termination.  
`B04` verifies the gift threshold when the checkout total is exactly 1,000:

```text
Input:
IMPORT stock.txt
PRICE A 1000
CART c
ADD c A 1
CHECKOUT c
QUIT

Expected output:
OK IMPORT 3
OK PRICE A 1000
OK CART c
OK ADD c A 1
RECEIPT c
  A x1 @1000 = 1000
TOTAL 1000
COST 4
GIFT A @4
PROFIT 992
BYE
```

#### Test Results

```text
Program: ./inventory
Tests:  ./tests

PASS P01
PASS P02
PASS P03
PASS P04
PASS P05
PASS P06
PASS P07
PASS P08
PASS P09
PASS P10
PASS X01
PASS X02
PASS X03
PASS X04
PASS X05
PASS X06
PASS X07
PASS X08
PASS X09
PASS X10
PASS X11
PASS X12
PASS X13
PASS X14
PASS X15
PASS X16
PASS X17
PASS X18
PASS X19
PASS X20
PASS U01
PASS U02
PASS U03
PASS U04
PASS U05
PASS U06
PASS U07
PASS U08
PASS U09
PASS U10
PASS I01
PASS I02
PASS I03
PASS I04
PASS I05
PASS I06
PASS I07
PASS I08
PASS I09
PASS I10
PASS B01
PASS B02
PASS B03
PASS B04
PASS B05
PASS B06
PASS B07
PASS B08
PASS B09
PASS B10

Result: 60 of 60 tests passed.
```

## 6. AI Usage

| Tool | Usage |
|:---|:---|
| **GPT-6 Luna** | Assisted in writing function and structure comments in `.h` files; collaboratively reviewed, organized, and clarified the assignment specifications. |
| **GPT-6 Sol** | Reviewed `.c` files, checking pointer usage, NULL dereferences, dangling pointers, matching `malloc()` / `free()` calls, and the timing of memory deallocation. |
| **Gemini 4 Neon** | Organized the I/O formats of each file and generated staged test data based on the project's development progress. |

All executable program code (except `checker.c`) was written by me, including the division of responsibilities among files and the design and drawing of the module relationship diagram.