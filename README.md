# Partitioning with Fiduccia–Mattheyses (FM) Algorithm

這個專案是一個 **2-way partitioning**（將 cells 分到 DieA / DieB）的小型實作，核心使用 **Fiduccia–Mattheyses (FM) 演算法** 來最小化 **cut size**（跨分割的 net 數量），同時遵守兩個 die 的 **面積 / utilization constraint**。

> 主要入口：`Partitioning.cpp`  
> 核心演算法：`FiducciaMattheysesAgorithm.h`（檔名含拼字 *Agorithm*，請勿改名以免 include 失敗）

---

## 專案結構

- `Partitioning.cpp`：`main()`，負責讀 input、初始化資料結構、呼叫 FM、輸出結果
- `Partitioning.h`：Partitioning 資料結構（libraries、cells、nets、constraint 等）
- `FiducciaMattheysesAgorithm.h`：FM 初始化與最佳化流程（gain、move、lock、pass…）
- `Header.h`：`Cell` / `Net` 類別（與 partition 狀態、net 連結關係等）
- `CellLibrary.h`：cell library（tech 對應到 cell area）
- `ParseFile.h`：字串 split / trim 等工具
- `SettingParameters.h`：全域參數（初始化策略、threshold 等）

---

## 編譯方式（g++ / clang++）

此專案用到 `std::filesystem`、`<thread>`、`<future>`，建議使用 **C++17** 以上：

```bash
g++ -std=c++17 -O2 -pthread Partitioning.cpp -o partitioning
# 或
clang++ -std=c++17 -O2 -pthread Partitioning.cpp -o partitioning
```

---

## 執行方式

```bash
./partitioning <input_file_path> <output_file_path> [INITAL_PARTITIONING_STYLE]
```

- `input_file_path`：測資檔（自訂格式，見下方）
- `output_file_path`：輸出檔路徑（若重名會自動加 `-1`, `-2`…）
- `INITAL_PARTITIONING_STYLE`（可選）：
  - `1`：依 cell library 的 area 分配初始 partition（較穩定）
  - `0`：random 分配初始 partition（可能需要多跑幾次才滿足 constraint）

---

## Input 檔案格式（依 `Partitioning.cpp` 的 parser）

程式會依序讀到以下關鍵字區塊（順序通常要合理）：

1) **Tech / Library**
- `NumTechs <n>`
- `Tech <TechName> <LibrarySize>`
- 接著讀 `LibrarySize` 行的 library cell：  
  `LibCell <CellType> <Height> <Width>`

> 實作在 `getCellLibrary()`：area 會用 `Height*Width*100`（把 utilization 用整數 0~100 表示）  

2) **Die / Utilization**
- `DieSize <X> <Y>` → die 面積 `X*Y`
- `DieA <TechName> <Util%>`（例如 70）
- `DieB <TechName> <Util%>`（例如 75）

3) **Cells**
- `NumCells <m>`
- 接著讀 `m` 行 cell：  
  `Cell <CellNumber> <TechName>`

4) **Nets**
- `NumNets <k>`
- 接著讀 `k` 個 net，每個 net 由 1 行 header + 多行 cells 組成：  
  `Net <NetNumber> <PinCount>`  
  接著 `PinCount` 行：`Cell <CellNumber>`

### 最小範例（示意）

```txt
NumTechs 2
Tech TA 2
LibCell MC1 69 176
LibCell MC2 40 100
Tech TB 2
LibCell MC1 80 200
LibCell MC2 50 120

DieSize 10175 8151
DieA TA 70
DieB TB 75

NumCells 3
Cell C1 TA
Cell C2 TA
Cell C3 TB

NumNets 2
Net N1 2
Cell C1
Cell C3
Net N2 2
Cell C2
Cell C3
```

---

## Fiduccia–Mattheyses (FM) 示意圖

下面用 **Mermaid** 畫一個 FM 典型流程圖（GitHub / GitLab 大多可直接渲染）：

```mermaid
flowchart TD
    A[讀入 Tech/Die/Cells/Nets] --> B[建立初始 Partition: DieA / DieB]
    B --> C[計算每個 Cell 的 Gain<br/>(Δcutsize)]
    C --> D[建立 Bucket List / Gain Table<br/>依 gain 分類]
    D --> E{還有可移動且不違反 constraint 的 cell?}
    E -- 有 --> F[挑選目前最大 gain 的 cell]
    F --> G[Move cell 到另一側<br/>並 Lock 住]
    G --> H[更新受影響 nets 與鄰居 cells 的 gain]
    H --> D
    E -- 沒有 --> I[完成一個 Pass<br/>找最佳 prefix move 序列]
    I --> J{cutsize 有改善?}
    J -- 有 --> K[套用最佳 prefix 結果<br/>開始下一個 Pass]
    J -- 沒有 --> L[停止 / 輸出最終 partition]
```

### 這份實作的大方向（對照原始 FM 概念）
- 先做一次初始切分（by area 或 random）
- 一個 pass 中反覆「挑 gain 最大且可行的 cell」→ move → lock → 更新 gain
- pass 結束後，選擇使 cutsize 最小的那段 move prefix 作為本輪結果
- 若仍可改善則繼續下一輪；否則停止（程式也支援多次 `optimizePartitioning()` 迭代）

---

## Output

程式最後會輸出：
- `CutSize`
- 執行時間（seconds）
- 實際寫出的 output 檔案路徑（若檔名重複會自動改名）

---

## 常見注意事項

- Windows / Visual Studio：若遇到 `std::filesystem` 相關錯誤，請確認編譯器版本與 C++17 設定
- `FiducciaMattheysesAgorithm.h` 檔名拼字目前如此，include 時需一致
- 若 input 中有找不到的 cell / net 格式不符，會丟 `runtime_error`

---

## License

若你有要放到 GitHub 公開，建議補一個 LICENSE（MIT / Apache-2.0 等）。
