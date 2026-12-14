# 程式碼檢討報告：UVa 10038 - Jolly Jumpers

## 1. 題目資訊

- **平台：** UVa
- **題號：** 10038
- **題目名稱：** Jolly Jumpers
- **題目連結：** [PDF](https://onlinejudge.org/external/100/10038.pdf)
- **語言與版本：** C++
- **提交結果：** Wrong Answer -> Accepted
- **原始碼（初始／失敗版）：** [3_10038_onClass.cpp](./3_10038_onClass.cpp)
- **原始碼（最終／通過版）：** [3_10038_afterClass_v1.cpp](./3_10038_afterClass_v1.cpp)、[3_10038_afterClass_v2.cpp](./3_10038_afterClass_v2.cpp)
- **檢討日期：** 2026-12-14

## 2. 用自己的話描述題目

- **輸入：** 包含多行測試資料，讀到檔案結尾（EOF）為止。每一行開頭是一個正整數 `n`（$0 < n \le 3000$），接著是 `n` 個整數組成的數列。
- **預期輸出：** 針對每一行輸入，判斷該數列是否為 jolly jumper，若是則輸出一行 `Jolly`，否則輸出一行 `Not jolly`。
- **主要規則與限制：**
  - 計算數列中每一對相鄰元素之間的絕對差值，總共會得到 `n - 1` 個差值。
  - 若這 `n - 1` 個絕對差值完整涵蓋 `1` 到 `n - 1` 之間的每一個整數（順序不拘、不可重複也不可缺漏），則稱為 jolly jumper。
  - 依題目定義，任何只包含單一整數的數列（`n = 1`）需要涵蓋的差值集合為空集合，因此一律屬於 `Jolly`。
  - 數列元素可能為負數，且相鄰兩數的差值可能超出 32 位元有號整數範圍。
- **核心任務：** 對每組輸入數列，正確計算所有相鄰元素的絕對差值，並驗證這些差值是否恰好構成集合 $\{1, 2, \dots, n - 1\}$。

## 3. 解題思路與策略

### 初始想法

- **課堂初版（`3_10038_onClass.cpp`）：** 讀題時僅從範例 `1 4 2 3` 的相鄰差值 `3, 2, 1` 反推規則，誤以為題目要求相鄰兩組差值必須每次遞減 1，因此寫出 `if (nowAbs - nextAbs != 1)`；同時也漏看了單一元素必為 `Jolly` 的規定，直接用 `if (n > 2) ... else isJolly = false;` 排除了所有 `n = 1` 與 `n = 2` 的合法測資，導致提交獲得 Wrong Answer。
- **排序通過版（`3_10038_afterClass_v1.cpp`）：** 釐清題意後，將所有 `n - 1` 個相鄰絕對差值存入 `vector<int> differences(n - 1)`，使用 `std::sort` 排序後逐一檢查 `differences[i] == i + 1`。這個版本成功通過線上評測，但時間複雜度為 $O(n \log n)$，且使用 32 位元 `int` 相減仍存在極端值溢位風險。
- **線性化嘗試與中途隱患：** 嘗試將時間複雜度降至 $O(n)$ 時，先試過使用 `std::set` 去重，但 `std::set` 底層為紅黑樹，插入仍是 $O(\log n)$，整體複雜度並未優於排序。改用布林陣列 `seen` 直接以差值為索引後，中途一度寫成 `vector<bool> seen(n - 1, false)`，雖然因 `vector<bool>` 以位元組塊配置記憶體而在線上評測碰巧通過，實際上當合法差值 `currentDiff == n - 1` 時會發生越界存取，且尚未處理 32 位元 `int` 相減溢位。

### 最終策略

- 在最終版 [3_10038_afterClass_v2.cpp](./3_10038_afterClass_v2.cpp) 中，捨棄額外的 `differences` 陣列與排序步驟，改以大小為 `n` 的布林陣列 `vector<bool> seen(n, false)` 直接標記索引 `1` 到 `n - 1` 的差值是否出現，並使用 `using LL = long long;` 儲存輸入數列與差值。
- **邊界與重複檢查順序：** 對每一對相鄰元素計算 `currentDiff = abs(input[i] - input[i + 1])`，先檢查 `currentDiff < 1 || currentDiff > n - 1`，再檢查 `seen[currentDiff]` 是否已為 `true`。先擋掉範圍外的值，能同時判斷非 jolly jumper 與保證後續存取 `seen[currentDiff]` 絕不越界。
- **鴿籠原理與單迴圈收斂：** 迴圈總共處理 `n - 1` 個差值；若每一個差值都落在 `1` 到 `n - 1` 之間且完全沒有重複，由鴿籠原理可知這 `n - 1` 個相異整數必然剛好填滿 $\{1, 2, \dots, n - 1\}$，因此迴圈結束後不需再寫第二個迴圈掃描 `seen`。
- **邊界條件處理：**
  - 當 `n = 1` 時，迴圈條件 `i < n - 1`（即 `0 < 0`）不成立，直接跳過迴圈並保留 `isJolly = true`，自然輸出 `Jolly`。
  - 當 `n = 2` 時，迴圈只執行一次，僅需驗證唯一差值是否等於 `1`。
  - 使用 `long long` 進行相減與取絕對值，避免兩個 32 位元極端 `int`（例如 `-2147483648` 與 `2147483647`）相減產生有號整數溢位。

### 複雜度分析

- **時間複雜度：** 單筆測資讀入數列花費 $O(n)$，驗證 `n - 1` 個差值並於布林陣列進行 $O(1)$ 查表與標記花費 $O(n)$，整體為 $O(n)$；若有 $T$ 筆測資，總時間複雜度為 $O(T \cdot n)$。
- **空間複雜度：** $O(n)$，包含儲存輸入數列的 `vector<LL> input(n)` 與標記出現狀態的 `vector<bool> seen(n, false)`。
- **為何符合限制：** 題目規定每組測資 $n \le 3000$，單組僅需數千次基本操作與數十 KB 記憶體，遠低於 UVa 評測的時間與記憶體上限。

## 4. 虛擬碼

```text
START
WHILE read integer n succeeds:
    Allocate 64-bit integer array input[0 .. n - 1]
    FOR i <- 0 TO n - 1:
        Read input[i]

    Allocate boolean array seen[0 .. n - 1], initialized to false
    isJolly <- true

    FOR i <- 0 TO n - 2:
        currentDiff <- abs(input[i] - input[i + 1])
        IF currentDiff < 1 OR currentDiff > n - 1 THEN
            isJolly <- false
            BREAK
        ELSE IF seen[currentDiff] == true THEN
            isJolly <- false
            BREAK
        ELSE
            seen[currentDiff] <- true

    IF isJolly == true THEN
        Print "Jolly\n"
    ELSE
        Print "Not jolly\n"
END
```

## 5. 失敗程式碼與正確程式碼對照

### 階段一：課堂失敗版（`3_10038_onClass.cpp`，Wrong Answer）

```cpp
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main()
{
	int n;
	while (cin >> n)
	{
		vector<int> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		int nowAbs = 0;
		int nextAbs = 0;
		bool isJolly = true;
		
		if (n > 2)
		{
			for (int i = 0; i < n - 2; i++)
			{
				nowAbs = abs(input[i] - input[i + 1]);
				nextAbs = abs(input[i + 1] - input[i + 2]);
				if (nowAbs - nextAbs != 1)
				{
					isJolly = false;
					break;
				}
			}
		}
		else
			isJolly = false;

		if (isJolly == true)
			cout << "Jolly\n";
		else
			cout << "Not jolly\n";
	}
}
```

**階段一失敗原因：**

- **直接技術原因：**
  1. 第 26 行以 `nowAbs - nextAbs != 1` 判斷，錯誤要求相鄰差值必須嚴格遞減 1，且未檢查差值範圍是否落在 `1` 到 `n - 1`。
  2. 第 20 與 33 到 34 行直接將所有 `n <= 2` 設為 `isJolly = false`，違反單一元素必為 `Jolly` 以及兩元素差值為 `1` 為 `Jolly` 的定義。
- **可重現失敗輸入：**
  1. `1 5`（`n = 1`）：正確為 `Jolly`，初版輸出 `Not jolly`。
  2. `2 10 11`（差值為 `1`）：正確為 `Jolly`，初版輸出 `Not jolly`。
  3. `4 1 3 2 5`（差值為 `2, 1, 3`，涵蓋 `1..3`）：正確為 `Jolly`，初版因 `2 - 1 == 1` 後 `1 - 3 != 1` 而誤輸出 `Not jolly`。
  4. `4 1 6 2 5`（差值為 `5, 4, 3`，未涵蓋 `1, 2`）：正確為 `Not jolly`，初版因 `5 - 4 == 1` 且 `4 - 3 == 1` 而誤輸出 `Jolly`。

### 階段二：課後排序通過版（`3_10038_afterClass_v1.cpp`，Accepted）

```cpp
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

int main()
{
	int n;
	while (cin >> n)
	{
		vector<int> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		// n 個數有 n - 1 個差值
		vector<int> differences(n - 1);
		for (int i = 0; i < n - 1; i++)
			differences[i] = abs(input[i] - input[i + 1]);

		sort(differences.begin(), differences.end());
		bool isJolly = true;
		for (int i = 0; i < n - 1; i++)
		{
			if ( (i + 1) != differences[i])
			{
				isJolly = false;
				break;
			}
		}
		if (isJolly == true)
			cout << "Jolly\n";
		else
			cout << "Not jolly\n";
	}
}
```

**階段二評析（已修正題意，但仍有優化與溢位空間）：**

- 此版正確對齊題目定義，將 `n - 1` 個差值排序後逐一比對 `i + 1`，並自然涵蓋 `n = 1` 與 `n = 2`，成功獲得 Accepted。
- 仍可改進之處：排序使時間複雜度為 $O(n \log n)$，且第 20 行 `abs(input[i] - input[i + 1])` 在 32 位元 `int` 極端測資（如 `2 -2147483648 2147483647`）下會發生有號整數溢位。

### 階段三：除錯中途版（`3_10038_afterClass_v2.cpp` 初期版本，潛在越界與溢位）

```cpp
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main()
{
	int n;
	while (cin >> n)
	{
		vector<int> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		// n 個數有 n - 1 個差值
		vector<bool> seen(n - 1, false);
		bool isJolly = true;
		int currentDiff = 0;
		for (int i = 0; i < n - 1; i++)
		{
			currentDiff = abs(input[i] - input[i + 1]);
			if (currentDiff < 1 || currentDiff > n - 1) // 差值在範圍外
			{
				isJolly = false;
				break;
			}
			else if (seen[currentDiff] == true) // 已經出現過
			{
				isJolly = false;
				break;
			}
			else
				seen[currentDiff] = true;
		}

		if (isJolly == true)
			cout << "Jolly\n";
		else
			cout << "Not jolly\n";
	}
}
```

**階段三潛在缺陷：**

- **直接技術原因：**
  1. 第 17 行將 `seen` 宣告為 `vector<bool> seen(n - 1, false)`，合法索引僅為 `0` 到 `n - 2`；但第 23 行放行了 `currentDiff == n - 1`，導致第 28 與 34 行存取 `seen[n - 1]` 時必然越界（未定義行為）。線上評測未當機僅是因 `vector<bool>` 以字組對齊配置記憶體而僥倖沒踩到非法頁。
  2. 第 22 行仍使用 32 位元 `int` 相減，在極端大數相減時存在溢位風險。
- **可重現問題輸入：**
  1. 範例輸入 `4 1 4 2 3`（`n = 4`）：`seen` 大小為 3，合法索引為 `0..2`，第一個差值 `currentDiff = 3` 存取 `seen[3]` 即發生越界。
  2. `2 -2147483648 2147483647`：`int` 相減溢位，在二補數環境下可能繞回為 `1` 而誤判為 `Jolly`。

### 階段四：最終正確程式碼（`3_10038_afterClass_v2.cpp`，Accepted）

```cpp
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
using LL = long long;

int main()
{
	int n;
	while (cin >> n)
	{
		vector<LL> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		// n 個數有 n - 1 個差值
		vector<bool> seen(n, false);
		bool isJolly = true;
		LL currentDiff = 0;
		for (int i = 0; i < n - 1; i++)
		{
			currentDiff = abs(input[i] - input[i + 1]);
			if (currentDiff < 1 || currentDiff > n - 1) // 差值在範圍外
			{
				isJolly = false;
				break;
			}
			else if (seen[currentDiff] == true) // 已經出現過
			{
				isJolly = false;
				break;
			}
			else
				seen[currentDiff] = true;
		}

		if (isJolly == true)
			cout << "Jolly\n";
		else
			cout << "Not jolly\n";
	}
}
```

**正確原因：**

- 第 18 行改為 `vector<bool> seen(n, false)`，合法索引涵蓋 `0` 到 `n - 1`，搭配第 24 行 `currentDiff < 1 || currentDiff > n - 1` 的前置過濾，確保所有 `seen[currentDiff]` 存取都在 `[1, n - 1]` 的合法範圍內。
- 第 6、13、20 行將輸入陣列與差值型別升級為 64 位元 `long long`，徹底消除 32 位元整數相減溢位風險。
- 透過範圍檢查與重複檢查搭配鴿籠原理，單次 $O(n)$ 迴圈即可完整判定所有合法、非法、重複差值與邊界測資，並通過線上評測獲得 Accepted。

## 6. 測試證據

以下測試表整合除錯過程中以 `g++ -std=c++17 -Wall -Wextra` 對最終版 `3_10038_afterClass_v2.cpp` 零警告編譯並實際執行的 8 筆測試輸出、線上評測 Accepted 結果，以及壓力情境之理論評估：

| 測試類別 | 輸入摘要 | 預期結果 | 實際結果 | 測試目的 |
|---|---|---|---|---|
| 一般案例（題目範例） | `4 1 4 2 3` 與 `5 1 4 2 -1 6` | `Jolly`、`Not jolly` | 本機實測輸出 `Jolly`、`Not jolly`；線上評測 Accepted | 驗證題目標準範例的正確性 |
| 一般案例（非遞減差值與錯位遞減） | `4 1 3 2 5`（差值 `2, 1, 3`）與 `4 1 6 2 5`（差值 `5, 4, 3`） | `Jolly`、`Not jolly` | 本機實測輸出 `Jolly`、`Not jolly` | 驗證已修正課堂初版誤要求差值遞減 1 的邏輯錯誤 |
| 邊界案例（極小長度） | `1 5` 與 `2 10 11` | `Jolly`、`Jolly` | 本機實測輸出 `Jolly`、`Jolly` | 驗證 `n = 1` 不進入迴圈直接通過，以及 `n = 2` 差值為 `1` 的邊界行為 |
| 極端案例（範圍內重複差值） | `4 1 2 1 3`（差值 `1, 1, 2`） | `Not jolly` | 本機實測輸出 `Not jolly` | 驗證僅檢查範圍不足，必須透過 `seen[currentDiff]` 擋掉重複差值 |
| 極端案例（32 位元相減溢位） | `2 -2147483648 2147483647` | `Not jolly` | 本機實測輸出 `Not jolly` | 驗證 `long long` 確實避免 32 位元有號整數相減溢位繞回為 `1` |
| 壓力情境（理論評估） | 多組測資且每組長度達上限 `n = 3000` | 於時間與記憶體限制內輸出正確結果 | 理論評估：每組 $O(n)$ 約 3000 次查表與數十 KB 記憶體；線上評測全部隱藏測資 Accepted | 驗證題目最大規模下的時間與空間可行性 |

**初始失敗案例說明：** 課堂初版 `3_10038_onClass.cpp` 在 `1 5`、`2 10 11`、`4 1 3 2 5` 皆誤判為 `Not jolly`，在 `4 1 6 2 5` 則誤判為 `Jolly`；中途版 `v2` 雖在線上評測碰巧通過，但在 `4 1 4 2 3` 會存取越界的 `seen[3]`，且在 `2 -2147483648 2147483647` 有溢位風險。最終版 `3_10038_afterClass_v2.cpp` 完整解決以上所有問題，8 筆本機實測與線上評測皆全數通過。

## 7. 差異分析與反思

### 關鍵差異

| 項目 | 失敗程式碼（課堂初版） | 正確程式碼（最終 v2 版） |
|---|---|---|
| 邏輯 | 誤判規則為相鄰差值須每次遞減 1（`nowAbs - nextAbs != 1`） | 以 `seen` 陣列驗證所有相鄰差值是否落在 `1..n-1` 且互不重複，並以鴿籠原理保證涵蓋全部所需數值 |
| 邊界條件 | 以 `if (n > 2)` 強制排除 `n = 1` 與 `n = 2`，全部回傳 `Not jolly` | 迴圈條件 `i < n - 1` 自然處理 `n = 1` 與 `n = 2`；`seen(n, false)` 消除索引差 1 越界；`long long` 防止 32 位元相減溢位 |
| 輸出處理 | 輸出格式正確（`Jolly\n`／`Not jolly\n`），但多數情境邏輯誤判導致 Wrong Answer | 所有一般、邊界與極端測資輸出皆符合規格，獲得 Accepted |
| 複雜度 | 時間 $O(n)$、空間 $O(n)$（但演算法不正確） | 時間 $O(n)$、空間 $O(n)$（較 `v1` 排序版 $O(n \log n)$ 更優，已達理論時間下界） |
| 程式碼品質 | 控制流程有錯誤的 `n > 2` 特判分支，且 `int` 相減無溢位保護 | 邏輯簡潔、無多餘特判、零編譯警告；仍有少許條件合併與型別細節可進一步精煉 |

### 反思

- **根本原因：** 寫題時沒有逐字核對英文題目定義（`take on all the values 1 through n - 1`），而是直接從單一範例的差值 `3, 2, 1` 自行腦補成遞減規律；另外在將演算法從排序改寫為直接查表時，未核對最大合法索引 `n - 1` 與陣列大小 `n - 1` 之間差 1 的邊界關係。
- **學到的教訓：**
  1. 題目範例只能用來輔助理解，絕不能取代正式定義；自己構造反例（例如非遞減的合法測資 `4 1 3 2 5`、遞減但缺值的非法測資 `4 1 6 2 5`、重複差值 `4 1 2 1 3`）比只測題目範例更能抓出邏輯盲點。
  2. 評測系統顯示 Accepted 不代表程式沒有未定義行為（如 `vector<bool> seen(n - 1)` 的越界存取），必須自行追蹤陣列最大合法索引與極端輸入的數值溢位。
  3. 當要檢查的數值集合剛好是連續小範圍整數 `1..n-1` 時，直接以數值作為布林陣列索引，比 `std::sort` 或 `std::set`（紅黑樹 $O(\log n)$）更直接且能達到線性時間 $O(n)$。
- **後續行動：**
  - 每次動手寫程式前，先確認最小規模邊界（`n = 1, 2`）並至少手寫一組非範例的正反例。
  - 凡是以計算結果作為陣列索引時，明確寫下索引範圍 `[min, max]` 並確認容器宣告大小至少為 `max + 1`。
  - 涉及兩個輸入整數相減或相乘時，先評估 32 位元 `int` 的最大差值與溢位風險，必要時提前使用 `long long`。

## 8. 進階優化與程式碼健檢

### 演算法與效能進階

- **漸進複雜度已達理論下界：** 判斷一組長度為 `n` 的數列是否為 jolly jumper，最壞情況下必須讀完所有 `n` 個整數，因此時間複雜度的理論下界為 $\Omega(n)$。最終版 `3_10038_afterClass_v2.cpp` 的 $O(n)$ 時間複雜度已經達到漸進最優，不存在更低階的時間演算法。
- **輸入串流化（節省空間常數）：** 目前程式先配置 `vector<LL> input(n)` 儲存整個數列（占 $8n$ bytes），但實際上每一步只需要前一項 `prev` 與目前這項 `curr`。若改為邊讀邊算，可完全省去 `input` 陣列，只保留 `seen` 陣列（約 $n / 8$ bytes）；唯一要注意的是，即使中途判定 `isJolly = false`，仍必須把該組剩餘的數字讀完，不能直接 `break` 離開輸入迴圈，否則會破壞下一組測資的對齊。
- **`vector<bool>` 與快取／位元組權衡：** `vector<bool>` 是標準庫特化版本，以每元素 1 bit 壓縮儲存，在 $n$ 很大時能減少 8 倍記憶體占用並提升快取命中率；但在 $n \le 3000$ 的小規模下，改用 `vector<uint8_t>` 或固定大小的 `std::bitset<3001>`（不需每組測資重新進行堆記憶體配置 `heap allocation`）能減少位元遮罩運算或記憶體配置開銷。
- **時間戳記陣列（Generation Counter）：** 若有多達數萬組測資且不想每次重新初始化 `seen`，可宣告一個全域 `int seenStamp[3001]` 與遞增的 `testId`，只要檢查 `seenStamp[d] == testId` 即可在 $O(1)$ 時間內等效清空陣列。
- **延伸學習關鍵字：** Streaming Algorithm、`std::bitset`、Cache Locality、Generation Counter（Timestamp Array）。

### 程式碼品質與 C++ 慣用法

- **標頭檔精確性：** 目前僅引入 `<cmath>` 來呼叫 `abs(long long)`。在 C++ 標準中，整數版本的 `std::abs(long long)` 定義於 `<cstdlib>`（`<cmath>` 主要提供浮點數重載，雖在多數編譯器與 C++17 後可間接通過，明確引入 `<cstdlib>` 更具可攜性）。
- **簡化布林判斷與合併分支：** `seen[currentDiff] == true` 與 `isJolly == true` 的 `== true` 屬於多餘寫法；此外兩個分別設定 `isJolly = false; break;` 的分支可利用 `||` 的短路求值（short-circuit evaluation）合併為單一條件，確保範圍檢查先於陣列索引。
- **縮窄變數作用域與加上 `const`：** `currentDiff` 只在 `for` 迴圈內部使用，宣告在迴圈內並加上 `const` 可避免迴圈外誤用並清楚表達其唯讀性質。
- **隱式型別轉換提醒：** `seen[currentDiff]` 會將有號 64 位元 `LL` 隱式轉為 `size_t`，雖然前置條件已保證 `1 <= currentDiff <= n - 1` 不會出錯，但在開啟嚴格警告（如 `-Wconversion`）時可轉為 `static_cast<size_t>(currentDiff)`。

局部改寫前後對照：

```cpp
// 改寫前
LL currentDiff = 0;
for (int i = 0; i < n - 1; i++)
{
	currentDiff = abs(input[i] - input[i + 1]);
	if (currentDiff < 1 || currentDiff > n - 1) // 差值在範圍外
	{
		isJolly = false;
		break;
	}
	else if (seen[currentDiff] == true) // 已經出現過
	{
		isJolly = false;
		break;
	}
	else
		seen[currentDiff] = true;
}

if (isJolly == true)
	cout << "Jolly\n";
else
	cout << "Not jolly\n";
```

```cpp
// 改寫後（需搭配 #include <cstdlib>）
for (int i = 0; i < n - 1; i++)
{
	const LL currentDiff = abs(input[i] - input[i + 1]);
	if (currentDiff < 1 || currentDiff > n - 1 || seen[static_cast<size_t>(currentDiff)])
	{
		isJolly = false;
		break;
	}
	seen[static_cast<size_t>(currentDiff)] = true;
}

cout << (isJolly ? "Jolly\n" : "Not jolly\n");
```

### 規模放大與延伸思考

- **資料規模放大至 $n = 10^7 \sim 10^8$：** 若單組數列長度放大上萬倍，`vector<LL> input(n)` 在 $n = 10^8$ 時會占用約 800 MB 記憶體而觸發 Memory Limit Exceeded，此時改用串流讀入（只保留 `prev` 與 `curr`）搭配位元壓縮的 `vector<bool>`（$10^8$ bits 約 12.5 MB）是必要手段，且需關閉同步（`ios::sync_with_stdio(false); cin.tie(nullptr);`）以消除大量輸入的 I/O 瓶頸。
- **數值範圍放大至 64 位元有號極值：** 目前使用 `long long` 能完全防範 32 位元 `int` 相減溢位，但若題目輸入本身高達 `LLONG_MIN` 與 `LLONG_MAX`，兩個 `long long` 相減仍會溢位。此時需改用無號 64 位元差值計算（先比較大小再以 `uint64_t` 相減，例如 `a > b ? static_cast<uint64_t>(a) - static_cast<uint64_t>(b) : static_cast<uint64_t>(b) - static_cast<uint64_t>(a)`），或在支援的編譯器下使用 `__int128`。
- **需求變更為多筆區間查詢或動態修改：** 若題目延伸為「給定長度 $n$ 的數列與 $Q$ 筆查詢，每次詢問子區間 $[l, r]$ 是否為 jolly jumper，甚至允許單點修改元素」，每次重掃會退化為 $O(Q \cdot n)$。此時可將相鄰差值視為新陣列 $D[i] = |A[i] - A[i + 1]|$，問題即轉換為判斷區間 $D[l \dots r - 1]$ 是否為 $1 \dots (r - l)$ 的排列（permutation），可透過隨機雜湊總和（Zobrist Hashing）搭配前綴和或 Fenwick Tree／Segment Tree 在 $O(\log n)$ 時間內完成查詢與更新。
- **延伸學習關鍵字：** Unsigned Difference Overflow Protection、`__int128`、Zobrist Hashing、Fenwick Tree（Binary Indexed Tree）、Segment Tree、Permutation Range Query。

## 9. AI 使用聲明

- AI 工具僅用於輔助學習，例如透過蘇格拉底式提問引導排查錯誤、釐清演算法複雜度與邊界風險，以及整理檢討報告草稿。
- 本人已獨立理解題意與錯誤成因、自行完成兩版通過程式碼的撰寫與修改、提交線上評測驗證，並審閱確認本報告內容與反思。

### AI 使用紀錄

| 題號／題目名稱 | 使用的 AI 工具 | 使用方式 | 獨立完成的驗證 |
|---|---|---|---|
| UVa 10038 / Jolly Jumpers | Antigravity（搭配 [janestreet/agent_skills: Agent skills](https://github.com/janestreet/agent_skills) 的 `socratic-tutor` 技能） | 在除錯對話中以 4 題診斷與蘇格拉底式提問，引導代入 `1 5`、`2 10 11`、`4 1 3 2 5`、`4 1 6 2 5` 發現題意誤解；指出 `std::set` 仍為 $O(n \log n)$ 並引導改用 `vector<bool> seen` 與鴿籠原理達到 $O(n)$；排查中途版 `seen(n - 1)` 越界 bug 與 32 位元相減溢位風險，並以 `g++ -std=c++17 -Wall -Wextra` 協助驗證 8 筆測資 | 自行撰寫 `3_10038_afterClass_v1.cpp` 與 `3_10038_afterClass_v2.cpp`，獨立推導出鴿籠原理省略第二迴圈、修正 `seen(n, false)` 與 `long long` 防溢位，並將 `v1` 與最終版 `v2` 提交線上評測確認獲得 Accepted |
| UVa 10038 / Jolly Jumpers | Antigravity | 協助依 `README_template.md` 與 `11501_CI001` 報告規範整理本份繁體中文程式碼檢討報告，包含四階段程式碼對照、英文虛擬碼與第 8 節進階優化健檢 | 透過提問確認報告架構與版本收錄範圍、審閱實作計畫，並核對題目資訊、程式碼演進、測試證據與反思內容皆與實際解題歷程一致 |

## 10. 最終複查清單

提交前請逐項確認：

- [ ] 題目資訊、原始碼連結與提交結果皆正確無誤。
- [ ] 題目描述與反思皆以自己的話撰寫。
- [ ] 解題策略、虛擬碼與複雜度分析與最終程式碼一致。
- [ ] 失敗程式碼說明已指出可重現的失敗案例或清楚交代不完整之處。
- [ ] 測試表格已包含一般案例、邊界案例與極端案例的佐證內容。
- [ ] AI 使用紀錄完整且準確。
