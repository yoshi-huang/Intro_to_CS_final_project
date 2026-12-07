# 商店庫存與多批次結帳系統

<div align="center">

[English](README.md) | **繁體中文**

</div>

以 C 語言實作的命令列商店系統，管理商品、進貨批次、購物車、促銷、結帳與累計財務資料 程式依照職責拆分模組，讓商品庫存、購物車和財務資料各自由對應模組管理 

## 0. Basic Information

| 項目 | 內容 |
| :--- | --- |
| 姓名　　　　　　　　　　| 黃宥熙 |
| 學號　　　　　　　　　　| 115550009 |
| GitHub Repo URL　　　| https://github.com/yoshi-huang/Intro_to_CS_final_project.git |
| 開發環境　　　　　　　 | 使用 WSL 或 Linux SSH 遠端開發；詳見下表 |
| 是否使用 AI　　　　　　| 是 (文書處理) |

兩組環境細節如下：

||項目 | 名稱 / 版本 |  
|:---|:--- | ---:|
|硬體環境|機型|ASUS TUF Gaming A14 FA401WU_FA401WU|
|       |處理器|AMD Ryzen AI 9 HX 370 w/ Radeon 890M|
|       |記憶體|16.0 GB RAM|
|       |儲存裝置|1TB SSD|
|軟體環境|作業系統|Windows 11 (wsl): Debian GNU/Linux 13 (trixie)|
|       |整合開發環境(IDE)|Visual Studio Code 1.149.0|
|       |開發語言|gcc (Debian 14.2.0-19) 14.2.0|

||項目 | 名稱 / 版本 |  
|:---|:--- | ---:|
|硬體環境|機型|HP Laptop 14-ep0xxx|
|       |處理器|13th Gen Intel(R) Core(TM) i7-1360P|
|       |記憶體|14.0 GB RAM|
|       |儲存裝置|1TB SSD|
|軟體環境|作業系統|Ubuntu 26.04.1 LTS|
|       |整合開發環境(IDE)|Visual Studio Code 1.149.0|
|       |開發語言|gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0|

## 1. Build and Run

在 Linux / WSL 環境的專案根目錄執行：

```sh
make
./inventory
```

Windows 可使用 `mingw32-make` 建置，執行產生的 `inventory.exe` 程式從標準輸入逐行讀取命令；使用 `QUIT` 結束 

### 2. Project Overview and Metadata

```text
.
├── assets/
│   ├── commands/       # 各命令操作示意圖
│   ├── modules/        # 模組手稿圖
│   ├── GanttChart.jpg
│   └── GitGraph.png
├── README.md
├── README.zh-TW.md
├── report.pdf
├── Makefile            # 建置設定
├── main.c              # 命令列程式入口
├── checker.c           # 測試檢查程式
├── src/
│   ├── checkout.c
│   ├── SL/              # Save / Load
│   ├── carts/           # 購物車及操作
│   ├── finance/         # 財務統計及報表
│   ├── promotion/       # 促銷規則
│   └── storage/         # 商品與庫存批次
└── tests/               # P、U、X、B、I 測試資料
```

### 程式碼統計

使用 `wc` 統計 `.c` 與 `.h` 檔案，排除 `checker.c`：

#### 總體統計

| 數值 | 統計項目 |
| ---: | --- |
| **1,410** | 程式碼行數（Lines） |
| **3,836** | 單字數（Words） |
| **34,621** | 字元數（Characters） |

- `.c` 檔案：9 個、 `.h` 檔案：9 個，合計 18 個檔案

#### 各模組檔案統計

| 模組 | 檔案 | Lines |
| --- | --- | ---: |
| main | `main.c` | 143 |
| Storage | `operations.h` | 26 |
|   | `storage.h` | 80 |
|   | `operations.c` | 178 |
|   | `storage.c` | 167 |
| Promotion | `operations.h` | 15 |
|   | `operations.c` | 14 |
|   | `promotion.h` | 13 |
| Carts | `operations.h` | 18 |
|   | `carts.c` | 230 |
|   | `operations.c` | 72 |
|   | `carts.h` | 87 |
| Finance | `operations.h` | 9 |
|   | `operations.c` | 34 |
|   | `finance.h` | 12 |
| Finance / checkout | `checkout.c` | 154 |
| SL | `operations.h` | 15 |
|   | `operations.c` | 143 |

#### 程式碼行數分布

```mermaid
xychart-beta
    title "各模組程式碼行數統計"
    x-axis ["Main", "SL", "Carts", "Storage", "Promotion", "Checkout", "Finance"]
    y-axis "程式碼行數 ( Lines )" 0 --> 500
    bar [143, 158, 407, 451, 42, 154, 55]
```
+ Storage 是程式碼量最大的模組，共 425 行；+ Carts 次之，共 407 行
+ Storage 與 Carts 合計 832 行，約占整個專案的 59%
+ Promotion 是最精簡的模組，共 42 行

## 3. Key Logic and Module

程式依「資料由哪個模組管理」劃分工作 各模組透過函式介面合作，結帳由購物車流程協調庫存、促銷與財務，SL 則統一處理狀態檔 

```mermaid
flowchart TD
    Main["main.c<br/>命令入口"]

    Main --> command

    subgraph command[" "]

        Storage["Storage<br/>商品與庫存"]
        Promotion["Promotion<br/>促銷規則"]
        Finance["Finance<br/>報表與財務"]
        checkout["Finance/checkout<br/>結帳交易"]
        Carts["Carts<br/>購物車管理"]
        SL["SL<br/>存檔與載入"]

        %% 存檔與載入模組的依賴
        Storage <-->| 保存 / 還原 | SL
        Finance <-->| 保存 / 還原 | SL 
        Promotion  <-->| 保存 / 還原 | SL

        %% 購物車與交易模組的依賴
        checkout -->|累計交易金額| Finance
        checkout -->|查詢商品、FIFO 扣庫存| Storage
        checkout -->|檢查、套用折扣| Promotion
        checkout -->|讀取購物車內容| Carts
        
    end
```

## 命令入口 `main.c`

`main()` 建立 Storage、CartList、Promotion 與 Finance，讀取命令與參數，再分派到相應模組 

```mermaid
flowchart TD
    Start([啟動]) --> Init[建立各模組狀態]
    Init --> Read[讀取命令與參數]
    Read <-->|商品 / 庫存| S[Storage 操作]
    Read <-->|促銷| P[Promotion 操作]
    Read <-->|購物車 / 結帳| C[Carts 操作]
    Read <-->|報表| F[Finance 操作]
    Read <-->|存檔 / 載入| SL[SL 操作]
    Read -->|QUIT| Free[釋放記憶體]
    Free --> End([結束])
```

+ `QUIT` 會釋放 Storage 和 CartList 的動態資料並結束程式 

## Storage：商品與庫存

**檔案：** `src/storage/storage.h`、`storage.c`、`operations.h`、`operations.c` 

Storage 維護按 PID 排序的 Product 清單；每個 Product 保存名稱、售價、庫存總量和 Batch 鏈結 Batch  

![Storage 模組手稿](assets/modules/feature_storage.png)

+ 依進貨次序串接，使用 `popStock()` (詳見 `checkout` ) 從最早批次取一件，耗盡時移除該批次，並返回 `Item` ：取出的單件資料

  ```c
  typedef struct Item {
      char pid[16];
      char name[32];
      int price;
      int bid;
      int cost;
  } Item ;
  ```

+ `IMPORT` 的 `parseStockLine()` 以 `###`、`@@@`、`&&&` 分欄，因此商品名稱可以含空格 新 PID 建立商品，重複 PID 會沿用原商品並追加新批次 
+ `PRICE` 設定單價；`AUTO` 依目前最舊批次成本計算售價；`QUERY` 顯示商品與各批次；`PULL` 領出指定數量 
+ `destroyStorage()` 釋放商品與剩餘批次 

<!--
![IMPORT](assets/commands/import.png) ![PRICE](assets/commands/price.png) ![AUTO](assets/commands/auto.png) ![QUERY](assets/commands/query.png)
-->

```mermaid
flowchart LR
    Storage["Storage<br/>head / tail / count"] --> ProductA["Product A<br/>pid, name, price, stock"]
    ProductA --> Batch1["Batch #1<br/>qty, cost"] --> Batch2["Batch #2<br/>qty, cost"] --> More["...較新的批次"]
    Storage --> ProductB["Product B<br/>依 PID 排序"]
    Pop["popStock()"] -->|FIFO 取最舊一件| Batch1
```

## Promotion：折扣

**檔案：** `src/promotion/promotion.h`、`operations.h`、`operations.c` 

Promotion 保存促銷商品 A、門檻數量、折扣商品 B 與折扣百分比

![Promotion 模組手稿](assets/modules/feature_promotion.png)

+ `PROMO` 設定規則；結帳時若購物車內 A 的數量達標，便對 B 套用折扣 
+ 促銷獨立成模組，讓結帳與 SL 都能透過同一份促銷狀態合作 

<!--
![PROMO](assets/commands/promo.png)
-->

## Carts：購物車

**檔案：** `src/carts/carts.h`、`carts.c`、`operations.h`、`operations.c`

CartList 維護購物車清單；每個 Cart 依 CID 識別，並以按 PID 排序的 CartItem 清單記錄數量 

![Carts 模組手稿](assets/modules/feature_carts.png)

+ `CART` 建立購物車
+ `ADD` 和 `REMOVE` 增減商品數量  
+ `REVIEW` 顯示購物車內容
+ `destroyCartList()` 釋放購物車和品項 

<!--
![CART](assets/commands/cart.png) ![ADD](assets/commands/add.png) ![REMOVE](assets/commands/remove.png) ![REVIEW](assets/commands/review.png)
-->

```mermaid
flowchart LR
    List["CartList<br/>head / tail / count"] --> CartA["Cart A<br/>cid"]
    CartA --> ItemA["CartItem A<br/>pid, qty"] --> ItemB["CartItem B<br/>pid, qty"]
    List --> CartB["Cart B<br/>cid"]
```

## Finance：庫存報表與累計財務

**檔案：** `src/finance/finance.h`、`operations.h`、`operations.c`、`src/checkout.c` 

Finance 累計 Revenue、COGS、Gift Cost  

![Finance 模組手稿](assets/modules/feature_finance.png)

+ `REPORT` 讀取 Storage 中尚有庫存的批次成本，輸出各商品庫存價值，並計算 

  ```
  Profit = Revenue − COGS − Gift Cost
  ```
  結帳把交易結果交給 Finance；報表不直接修改庫存 

<!--
<img src="assets/commands/report.png" width="30%" alt="REPORT">
-->

### Finance / checkout：結帳交易

![CHECKOUT](assets/commands/checkout.png)

+ 結帳先檢查購物車存在、非空，並逐項確認商品、售價和庫存  
+ 檢查完成後才印收據、計算折扣並以 FIFO 扣除商品
+ 每滿 1000 元依規則產生贈品名額，選取有價格和庫存的商品中單位毛利最低者作贈品
+ 最後更新 Finance 並調用 `removeCart()` 刪除購物車

```mermaid
flowchart TD
    Begin["CHECKOUT <cid> "] --> Exists{購物車存在且有品項？}
    Exists -->|否| Error[輸出錯誤並返回]
    Exists -->|是| Validate[確認商品、價格、庫存]
    Validate --> Valid{全部有效？}
    Valid -->|否| Error
    Valid -->|是| Price[計算售價與促銷折扣]
    Price --> FIFO[Storage 依 FIFO 扣商品]
    FIFO --> Gift[計算贈品名額並扣贈品庫存]
    Gift --> Finance[更新營收、COGS、贈品成本]
    Finance --> Remove[移除已結帳購物車]
```

+ 錯誤訊息由各操作所在模組檢查與輸出  
  > 購物車命令先檢查 Cart，再查商品；CHECKOUT 按購物車、商品、價格、庫存的順序驗證 

## SL：SAVE / LOAD 狀態存檔

**檔案：** `src/SL/operations.h`、`operations.c` SL 沒有獨立手稿圖，以下以流程圖說明 

+ `SAVE` 儲存下一個批次 ID、商品與名稱、促銷、累計財務值及批次；購物車不列入狀態檔 
+ `LOAD` 開啟檔案成功後重建商品、批次 FIFO 順序、促銷和財務資料；若檔案無法開啟，輸出 `ERR FILE_OPEN` 並返回，原狀態不清除 

```mermaid
flowchart LR
    Save["SAVE"] --> File["狀態檔<br/>NEXT_BATCH / PRODUCTS / PROMO / TOTALS / BATCHES"]
    File --> Load["LOAD"]
    Save --> Storage["Storage 商品與批次"]
    Save --> Promo["Promotion 規則"]
    Save --> Finance["Finance 累計值"]
    Storage --> Load
    Promo --> Load
    Finance --> Load
```
## 4. Development process

開發期間透過階段性規劃與 Git 提交持續調整功能和模組；下圖呈現專案時程及版本演進 

![開發時程](assets/GanttChart.jpg)

![Git 提交歷程](assets/GitGraph.png)

## 5. Testing

`tests/` 目前收錄共五組，60 筆測試：
| 測試組 | 範圍 | 數量 |
| :--- | :--- | ---: |
| `P01` – `P10` | 初始提供的 10 筆測試 | 10 |
| `U01` – `U10` | 單一命令或單一功能 | 10 |
| `X01` – `X20` | 多個互相依賴功能的交叉操作 | 20 |
| `B01` – `B10` | 邊界條件 | 10 |
| `I01` – `I10` | 多操作流程及狀態保存／載入等整合情境 | 10 |

每個測試目錄包含輸入、預期輸出及所需資料檔；部分測試另含預期產生的狀態檔 `checker.c` 是檢查程式，不屬於 `inventory` 的建置來源 

以下例子保留環境紀錄中各測試組的代表情境，測試細項集中列於本章 

### 標準測試 P01–P10 

`P01` – `P10` 是隨開發步驟逐步加入功能時使用的階段測試，並非一組綜合測試 每完成一階段，就以表中測試確認該階段涵蓋的功能 這組測試的階段對應列在下表：

| 階段 | 實作內容 | 對應測試 |
| --- | --- | --- |
| 1 | `IMPORT`、`PRICE`、`QUERY`、`REPORT`、`QUIT` | P02 |
| 2 | `CART`、`ADD`、`CHECKOUT`（尚未實作贈品時輸出 `GIFT none`） | P03、P04、P10 |
| 3 | `PROMO` | P05 |
| 4 | 贈品 | P06 |
| 5 | `SAVE`、`LOAD` | P01、P07、P08 |
| 6 | 所有錯誤訊息 | P09 |

### 單元測試 U01–U10

單元測試針對單一功能  
`U01` 驗證 `IMPORT` 與 `QUERY` (較 P 測試細分)：

```text
輸入：
IMPORT stock.txt
QUERY A
QUIT

預期輸出：
OK IMPORT 3
QUERY A Alpha price=none stock=20
  #1 qty=20 cost=4
BYE
```

### 交叉測試 X01–X20

交叉測試驗證相依命令合作  
`X08` 測試測試 `SL 模組`、`Storage 模組` 兩者協作：

```text
輸入：
IMPORT stock.txt
PRICE A 10
SAVE one.txt
PRICE A 20
LOAD one.txt
QUERY A
QUIT

預期輸出：
OK IMPORT 3
OK PRICE A 10
OK SAVE
OK PRICE A 20
OK LOAD
QUERY A Alpha price=10 stock=20
  #1 qty=20 cost=4
BYE
```

### 整合測試 I01–I10

整合測試涵蓋多項操作與模組協作  
`I10` 結帳並存檔後，重新啟動程式載入狀態，再核對查詢與報表 

第一次執行的輸入：

```text
輸入：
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

產生的 `end.txt`：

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

第二次執行的輸入與預期輸出：

```text
輸入：
LOAD end.txt
QUERY A
REPORT
QUIT

預期輸出：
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

### 邊界測試 B01–B10

邊界測試檢查邊界資料是否造成錯誤運算或非預期退出  
`B04` 驗證結帳金額剛好達到 1000 的贈品門檻：

```text
輸入：
IMPORT stock.txt
PRICE A 1000
CART c
ADD c A 1
CHECKOUT c
QUIT

預期輸出：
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

#### 測試結果

```
Program: ./inventory
Tests:   ./tests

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

| 工具 | 使用場景 |
|:---|:---|
| **GPT-6 Luna** | 協助撰寫 `.h` 檔中的函式與結構註釋；共同閱讀、整理及釐清作業規格 |
| **GPT-6 Sol** | 審閱 `.c` 檔，檢查指標使用、NULL 解參考、懸空指標，以及 `malloc()` / `free()` 的配對和記憶體釋放時機 |
| **Gemini 4 Neon** | 整理各檔案的I/O格式，並依照目前開發進度產生階段性測試資料 |

所有執行程式碼（`checker.c` 除外）均由本人撰寫，包括各檔案的功能分工，以及模組關係圖的設計與繪製