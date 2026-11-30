# 程式碼檢討報告：UVa 10057 - A mid-summer night's dream.

## 1. 題目資訊

- **平台：** UVa
- **題號：** 10057
- **題目名稱：** A mid-summer night's dream.
- **題目連結：** [PDF](https://onlinejudge.org/external/100/10057.pdf)
- **語言與版本：** C++
- **提交結果：** Wrong Answer -> Accepted
- **原始碼（初始／失敗版）：** [6_10057_onClass.cpp](./6_10057_onClass.cpp)
- **原始碼（最終／通過版）：** [6_10057_afterClass.cpp](./6_10057_afterClass.cpp)
- **檢討日期：** 2026-11-30

## 2. 用自己的話描述題目

- **輸入：** 包含多組測試資料，讀到檔案結尾（EOF）為止。每組測資先給定一個正整數 `n`（`0 < n <= 1000000`），接著給出 `n` 個小於 `65536` 的無號整數 $X_1, X_2, \dots, X_n$。
- **預期輸出：** 對每組測資輸出一行，包含三個以單一空白分隔的整數：
  1. 能讓絕對偏差總和 $\sum_{i=1}^{n} |X_i - A|$ 達到最小值的最小可能整數 `A`。
  2. 在輸入的 `n` 個數字中，有多少個數字滿足最佳 `A` 的性質（即該數字本身能讓絕對偏差總和達到最小）。
  3. 總共有多少個不同的整數值可以作為最佳 `A`（這些整數不一定要出現在輸入中）。
- **主要規則與限制：**
  - 每組測資最多有 $1,000,000$ 個數字，且所有數值皆落於 `0` 到 `65535` 之間。
  - 第二個輸出只統計輸入陣列中實際出現且滿足條件的元素個數；第三個輸出則統計所有滿足條件的整數值個數。
- **核心任務：** 利用排序後的中位數性質找出最佳整數 `A` 的合法區間，進而算出最小合法 `A`、落於該區間內的輸入元素個數 `b`，以及該區間包含的整數總數 `c`。

## 3. 解題思路與策略

### 初始想法

- 第一時間知道最小化絕對偏差總和 $\sum_{i=1}^{n} |X_i - A|$ 與數列中位數有關，因此先將輸入存入 `vector<unsigned int>` 並以 `std::sort` 由小到大排序。
- 初版程式先設 `A = input[n / 2]` 與 `c = 1`，再判斷若 `n >= 2 && n % 2 == 0 && input[n / 2 - 1] < A`，就把 `A` 改為較小的左中位數 `input[n / 2 - 1]`，並將 `c` 設為 `2`。接著用單一迴圈計算 `input[i] == A` 的次數作為 `b`。
- 這個做法存在兩個關鍵誤解：
  1. 當 `n` 為偶數且兩個中位數 `input[n / 2 - 1]` 與 `input[n / 2]` 不相等時，介於兩者之間的任意整數都能使絕對偏差總和達到最小值，合法整數個數 `c` 不是固定為 `2`，而是 `input[n / 2] - input[n / 2 - 1] + 1`。
  2. 統計 `b` 時只計算等於最小 `A` 的輸入元素，忽略了在 `n` 為偶數且兩中位數相異時，等於右中位數 `input[n / 2]` 的輸入元素同樣能讓絕對偏差總和達到最小。
- 由於題目兩組範例測資（`10, 10` 與 `1, 2, 2, 4`）的兩個中位數恰好相等，初版第 21 行的 `if` 條件完全沒有被觸發，導致程式能通過範例卻在線上評測得到 Wrong Answer。

### 最終策略

- 將排序後的處理明確區分為 `n % 2 == 0`（偶數筆資料）與 `else`（奇數筆資料）兩個分支：
  - **當 `n` 為偶數時：** 設左中位數為 `input[n / 2 - 1]`、右中位數為 `input[n / 2]`。任何整數 $A \in [\text{input}[n/2 - 1], \text{input}[n/2]]$ 的左右兩側各有相同數量的元素，移動 $A$ 時左側距離的增減恰好與右側抵銷，因此總偏差維持最小值。故最小合法值 `A = input[n / 2 - 1]`，合法整數總數 `c = input[n / 2] - input[n / 2 - 1] + 1`，並遍歷陣列統計所有滿足 `input[n / 2 - 1] <= input[i] && input[i] <= input[n / 2]` 的元素個數作為 `b`。
  - **當 `n` 為奇數時：** 唯一能使絕對偏差總和最小的整數是正中央元素 `A = input[n / 2]`，因此 `c = 1`，並遍歷陣列統計 `input[i] == A` 的元素個數作為 `b`。
- 邊界情況也一併成立：當 `n = 1` 時進入奇數分支，`n / 2 = 0` 不會越界，輸出 `input[0] 1 1`；當 `n` 為偶數且兩中位數相等時，`c = input[n / 2] - input[n / 2 - 1] + 1 = 1`，且區間條件退化為等於該中位數。

### 複雜度分析

- **時間複雜度：** 單組測資為 $O(n \log n)$，主要花費在 `std::sort` 對 `n` 個元素排序；讀入資料與遍歷統計 `b` 皆為 $O(n)$。
- **空間複雜度：** $O(n)$，使用 `vector<unsigned int> input(n)` 儲存當前測資的所有數值。
- **為何符合限制：** 單組測資最大 `n = 1,000,000` 時，`vector<unsigned int>` 約佔用 4 MB 記憶體，遠低於線上評測記憶體限制；$O(n \log n)$ 排序搭配單次線性掃描也能在時間限制內完成並獲得 Accepted。

## 4. 虛擬碼

```text
START
WHILE read n from standard input succeeds:
    Allocate array input of size n
    FOR i FROM 0 TO n - 1:
        Read input[i]

    Sort input in non-decreasing order
    b <- 0
    c <- 0

    IF n % 2 == 0 THEN
        A <- input[n / 2 - 1]
        c <- input[n / 2] - input[n / 2 - 1] + 1
        FOR i FROM 0 TO n - 1:
            IF input[n / 2 - 1] <= input[i] AND input[i] <= input[n / 2] THEN
                b <- b + 1
    ELSE
        A <- input[n / 2]
        c <- 1
        FOR i FROM 0 TO n - 1:
            IF input[i] == A THEN
                b <- b + 1

    Print A, " ", b, " ", c, "\n"
END
```

## 5. 失敗程式碼與正確程式碼對照

### 失敗程式碼（階段一：課堂初版 `6_10057_onClass.cpp`）

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
	unsigned int n;
	while (cin >> n)
	{
		vector<unsigned int> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		sort(input.begin(), input.end());
		int A;
		int b = 0; //  how many numbers are there in the input that satisfy the property of A
		int c = 1; //  how many possible different integer values are there for A
		A = input[n / 2];
		if (n >= 2 && n % 2 == 0 && input[n / 2 - 1] < A)
		{
			A = input[n / 2 - 1];
			c = 2;
		}

		for (int i = 0; i < n; i++)
		{
			if (input[i] == A)
				b++;
		}
		//if (n >= 2 && n % 2 == 0 && input[n / 2 - 1] != A)
		//	c = 2;

		cout << A << " " << b << " " << c << "\n";
	}
}
```

**階段一失敗原因：**

- **直接技術原因：**
  1. 第 24 行在偶數且兩中位數相異時，將 `c` 固定設為 `2`，忽略了介於 `input[n / 2 - 1]` 與 `input[n / 2]` 之間的所有整數也能使絕對偏差總和最小。
  2. 第 29 行計算 `b` 時僅比對 `input[i] == A`，漏算了輸入中與另一個中位數 `input[n / 2]` 相等的數字。
- **範例盲點與可重現反例：** 題目兩組範例（`10, 10` 與 `1, 2, 2, 4`）皆滿足 `input[n / 2 - 1] == input[n / 2]`，第 21 行 `if` 完全不成立，因此範例看似正確。若輸入 `n = 2`、數列 `{1, 5}`，任何 $A \in \{1, 2, 3, 4, 5\}$ 皆使 $|1 - A| + |5 - A| = 4$ 最小，正確輸出應為 `1 2 5`，但初版輸出 `1 1 2`，導致 Wrong Answer。

### 失敗程式碼（階段二：除錯中途版 `6_10057_afterClass.cpp`）

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
	unsigned int n;
	while (cin >> n)
	{
		vector<unsigned int> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		sort(input.begin(), input.end());
		int A;
		int b = 0; //  how many numbers are there in the input that satisfy the property of A
		int c = 0; //  how many possible different integer values are there for A (these values need not be present in the input)
		
		if (n % 2 == 0)
		{
			A = input[n / 2 - 1];
			c = input[n / 2] - input[n / 2 - 1] + 1;
		}
		else
		{
			A = input[n / 2];
			c = 1;
		}

		for (int i = 0; i < n; i++)
		{
			if (input[i] == A)
				b++;
		}

		cout << A << " " << b << " " << c << "\n";
	}
}
```

**階段二失敗原因：**

- **直接技術原因：** 除錯過程中先修正了第 21 到 30 行的奇偶分支，使 `A` 與 `c` 的公式皆正確；但第 32 到 36 行的計數迴圈仍保留 `if (input[i] == A)`，在偶數筆資料且 `input[n / 2 - 1] < input[n / 2]` 時依然漏算右中位數 `input[n / 2]`。
- **可重現反例：** 若輸入 `n = 4`、數列 `{1, 2, 5, 10}`，合法區間為 `[2, 5]`（最小偏差總和為 `12`），輸入中有 `2` 與 `5` 共 `2` 個數字滿足性質，正確輸出應為 `2 2 4`，但中途版僅計數等於 `2` 的元素而輸出 `2 1 4`，因此再次得到 Wrong Answer。

### 正確程式碼（最終通過版 `6_10057_afterClass.cpp`）

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
	unsigned int n;
	while (cin >> n)
	{
		vector<unsigned int> input(n);
		for (int i = 0; i < n; i++)
			cin >> input[i];

		sort(input.begin(), input.end());
		int A;
		int b = 0; //  how many numbers are there in the input that satisfy the property of A
		int c = 0; //  how many possible different integer values are there for A (these values need not be present in the input)
		
		if (n % 2 == 0)
		{
			A = input[n / 2 - 1];
			c = input[n / 2] - input[n / 2 - 1] + 1;
			for (int i = 0; i < n; i++)
			{
				if (input[n / 2 - 1] <= input[i] && input[i] <= input[n / 2])
					b++;
			}
		}
		else
		{
			A = input[n / 2];
			c = 1;
			for (int i = 0; i < n; i++)
			{
				if (input[i] == A)
					b++;
			}
		}

		cout << A << " " << b << " " << c << "\n";
	}
}
```

**正確原因：**

- 排序後陣列維持非遞減順序：
  - 當 `n` 為偶數時，`input[n / 2 - 1]` 與 `input[n / 2]` 構成所有最佳整數 `A` 的閉區間端點。第 24 行計算 `input[n / 2] - input[n / 2 - 1] + 1` 精確涵蓋整個整數區間；第 27 行以 `input[n / 2 - 1] <= input[i] && input[i] <= input[n / 2]` 統計輸入中所有落於該區間的元素（因已排序，這些元素即為所有等於左中位數或右中位數的輸入項）。
  - 當 `n` 為奇數時，唯一最佳值為 `input[n / 2]`，第 34 行設 `c = 1`，第 37 行精確統計所有等於 `A` 的輸入元素。
- 代入先前失敗的兩組反例：`{1, 5}` 輸出 `1 2 5`，`{1, 2, 5, 10}` 輸出 `2 2 4`，皆與數學推導結果一致並獲得線上評測 Accepted。

## 6. 測試證據

以下測試表依題目範例、程式碼靜態推導與線上評測結果整理（未於本機重新編譯執行壓力實測）：

| 測試類別 | 輸入摘要 | 預期結果 | 實際結果 | 測試目的 |
|---|---|---|---|---|
| 一般案例（題目範例） | 兩組範例：`n = 2`（`10, 10`）與 `n = 4`（`1, 2, 2, 4`） | `10 2 1` 與 `2 2 1` | 靜態推導與預期完全一致（線上評測 Accepted） | 驗證題目範例與偶數中位數相等情況 |
| 一般案例（偶數相異中位數） | `n = 2`（`1, 5`）與 `n = 4`（`1, 2, 5, 10`） | `1 2 5` 與 `2 2 4` | 靜態推導：`{1, 5}` 得 `A = 1, c = 5, b = 2`；`{1, 2, 5, 10}` 得 `A = 2, c = 4, b = 2` | 驗證偶數兩中位數相異時的區間長度 `c` 與區間元素計數 `b` |
| 邊界案例 | 最小筆數 `n = 1` 且數值為上下界 `0` 或 `65535` | `0 1 1` 與 `65535 1 1` | 靜態推導：進入奇數分支，`n / 2 = 0`，`c = 1, b = 1`，無越界或溢位 | 驗證單一元素邊界與題目值域上下界（`0 <= X_i < 65536`） |
| 極端案例 | 奇數重複中位數 `n = 5`（`2, 5, 5, 5, 9`）；偶數雙中位數皆重複 `n = 6`（`1, 2, 2, 5, 5, 9`）；全相同數列 `n = 4`（`7, 7, 7, 7`） | `5 3 1`、`2 4 4`、`7 4 1` | 靜態推導：`{2, 5, 5, 5, 9}` 精確計數三個 `5`；`{1, 2, 2, 5, 5, 9}` 統計 `[2, 5]` 內四個元素且 `c = 5 - 2 + 1 = 4`；全相同時 `c = 1` 且 `b = 4` | 驗證重複元素與區間端點重複出現時的計數正確性 |
| 壓力情境（理論評估） | 單組最大輸入 `n = 1000000`，數值落於 `0` 到 `65535` | 於時間與記憶體限制內完成並輸出正確結果 | `vector<unsigned int>` 約佔 4 MB，搭配 $O(n \log n)$ 排序與單次線性掃描，已通過線上評測大測資 | 驗證最大規模測資下的複雜度與記憶體使用可行性 |

**初始失敗案例說明：** 階段一初版在 `n = 2`、`{1, 5}` 即輸出 `1 1 2`（同時錯在 `b` 與 `c`）；階段二中途版修正 `c` 後，在 `n = 4`、`{1, 2, 5, 10}` 仍輸出 `2 1 4`（錯在 `b` 未計入右中位數 `5`）。最終版將偶數分支的 `b` 改為判斷 `input[n / 2 - 1] <= input[i] && input[i] <= input[n / 2]` 後，徹底解決兩階段的失敗情形。

## 7. 差異分析與反思

### 關鍵差異

| 項目 | 失敗程式碼 | 正確程式碼 |
|---|---|---|
| 邏輯 | 初版將偶數相異中位數的 `c` 寫死為 `2` 且 `b` 只比對 `A`；中途版修正了 `c`，但 `b` 仍只比對 `A` | 明確分流奇偶情況：偶數時計算區間長度 `c = input[n / 2] - input[n / 2 - 1] + 1`，並統計閉區間 `[input[n / 2 - 1], input[n / 2]]` 內的輸入元素個數 `b`；奇數時 `c = 1` 且統計等於 `A` 的個數 |
| 邊界條件 | `n` 為偶數且 `input[n / 2 - 1] < input[n / 2]` 時結果錯誤；僅在兩中位數相等時碰巧通過 | 正確處理 `n = 1`、奇數筆、偶數同中位數與偶數相異中位數所有情況 |
| 輸出處理 | 輸出格式正確，但第二與第三個輸出數值在偶數相異中位數測資錯誤，導致 Wrong Answer | 三個輸出數值與單一空白分隔格式皆符合題目規格，獲得 Accepted |
| 複雜度 | 時間 $O(n \log n)$、空間 $O(n)$ | 時間 $O(n \log n)$、空間 $O(n)$（修正邏輯不改變漸進複雜度） |
| 程式碼品質 | 初版保留註解掉的舊判斷且用單一條件混處理奇偶；`unsigned int n` 與 `int i`、以及 `unsigned int` 元素與 `int A` 存在型別混用 | 奇偶分支結構清楚易讀，移除多餘註解；仍有 `unsigned int` 與 `int` 混用及兩分支重複迴圈的小細節可再精簡 |

### 反思

- **根本原因：** 兩組範例測資雖然都是偶數長度，但中間兩個元素恰好相等，使初版程式完全沒走到關鍵分支就通過範例，造成「程式應該沒問題」的錯覺；同時在解題初期沒有嚴格區分「輸入中滿足最佳性質的元素個數 `b`」與「所有合法整數 `A` 的區間長度 `c`」，以致第一輪修改只修了 `c` 卻漏掉 `b`。
- **學到的教訓：** 通過範例測資不代表覆蓋所有邏輯分支。只要程式存在條件分支（特別是奇偶分類與大小比較），提交前必須自行構造能觸發每個分支的最小反例（例如 `{1, 5}` 與 `{1, 2, 5, 10}`），並對照題目原文逐項手算三個輸出值是否與程式一致。
- **後續行動：**
  - **測資設計習慣：** 未來解中位數或區間統計題目時，固定自測「`n = 1`」、「奇數含重複」、「偶數兩中位數相等」與「偶數兩中位數相異且皆有重複」四類測資。
  - **演算法延伸優化（計數排序概念）：** 本題所有數值皆為小於 `65536` 的非負整數，若改用長度 `65536` 的頻率陣列統計各數值出現次數，再線性掃描前綴和找出第 `n / 2` 與 `n / 2 + 1` 個元素的位置，即可將時間複雜度從 $O(n \log n)$ 降為 $O(n + V)$、空間複雜度從 $O(n)$ 降為 $O(V)$（其中 $V = 65536$）。
  - **排序解法的程式碼精簡：** 若維持 `std::sort` 解法，可統一令 `left = input[(n - 1) / 2]` 與 `right = input[n / 2]`，奇偶情況即可共用 `A = left`、`c = right - left + 1`，並用單一迴圈或 `std::upper_bound(input.begin(), input.end(), right) - std::lower_bound(input.begin(), input.end(), left)` 在 $O(\log n)$ 時間求得 `b`。
  - **效能與型別一致化：** 面對 $n \le 1,000,000$ 的大型測資，可加上 `ios::sync_with_stdio(false); cin.tie(nullptr);` 加速 I/O；並統一使用 `int` 宣告 `n`、`i`、`A` 與 `vector<int>`（數值最大僅 `65535`，完全不會溢位），避免有號與無號整數比較警告。

## 8. AI 使用聲明

- AI 工具僅用於輔助學習，例如透過提問引導排查錯誤、釐清觀念與整理報告內容。
- 本人已獨立理解問題原因、完成程式碼修改、通過線上評測驗證，並審閱確認本報告的反思內容。

### AI 使用紀錄

| 題號／題目名稱 | 使用的 AI 工具 | 使用方式 | 獨立完成的驗證 |
|---|---|---|---|
| UVa 10057 / A mid-summer night's dream. | Antigravity（搭配 [janestreet/agent_skills: Agent skills](https://github.com/janestreet/agent_skills) 的 `socratic-tutor` 技能） | 在除錯對話中以蘇格拉底式提問，引導代入 `{1, 5}` 與 `{1, 2, 5, 10}` 等反例手算絕對偏差總和，逐步釐清範例盲點、合法整數區間個數 `c` 與輸入符合個數 `b` 的差別 | 自行推導一般式、完成 `6_10057_afterClass.cpp` 兩階段修改，並提交線上評測確認獲得 Accepted |
| UVa 10057 / A mid-summer night's dream. | Antigravity | 協助依 `README_template.md` 與 `11501_CI001` 技能規範整理本份繁體中文檢討報告草稿 | 自行確認題目資訊、三階段程式碼對照、英文虛擬碼、除錯歷程與反思內容皆與實際過程一致 |

## 9. 最終複查清單

提交前請逐項確認：

- [ ] 題目資訊、原始碼連結與提交結果皆正確無誤。
- [ ] 題目描述與反思皆以自己的話撰寫。
- [ ] 解題策略、虛擬碼與複雜度分析與最終程式碼一致。
- [ ] 失敗程式碼說明已指出可重現的失敗案例或清楚交代不完整之處。
- [ ] 測試表格已包含一般案例、邊界案例與極端案例的佐證內容。
- [ ] AI 使用紀錄完整且準確。
