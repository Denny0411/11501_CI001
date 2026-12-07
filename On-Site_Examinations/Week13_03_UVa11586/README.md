# 程式碼檢討報告：UVa 11586 - Train Tracks

## 1. 題目資訊

- **平台：** UVa
- **題號：** 11586
- **題目名稱：** Train Tracks
- **題目連結：** [PDF](https://onlinejudge.org/external/115/11586.pdf)
- **語言與版本：** C++
- **提交結果：** Wrong Answer -> Accepted
- **原始碼（初始／失敗版）：** [3_11586_onClass.cpp](./3_11586_onClass.cpp)、[3_11586_v2_onClass.cpp](./3_11586_v2_onClass.cpp)
- **原始碼（最終／通過版）：** [3_11586_afterClass.cpp](./3_11586_afterClass.cpp)
- **檢討日期：** 2026-12-07

## 2. 用自己的話描述題目

- **輸入：** 第一行是一個整數，代表接下來有幾組測試資料。之後每一行對應一組測資，包含 `1` 到 `50` 塊以空白分隔的火車軌道；每塊軌道由兩個字元描述兩端接頭，`M` 代表公接頭（male），`F` 代表母接頭（female），因此每塊軌道可能是 `MM`、`MF`、`FM` 或 `FF`。
- **預期輸出：** 對每組測資輸出一行，若能將該組所有軌道接成單一封閉迴圈則輸出 `LOOP`，否則輸出 `NO LOOP`。
- **主要規則與限制：**
  - 每組測資必須用完所有給定的軌道，且最終只能形成單一簡單迴圈，不能有分岔或死路。
  - 接頭配對必須嚴格遵守一公配一母（每個 `M` 只能接到一個 `F`）。
  - 軌道具有彈性，不需考慮實際長度與彎曲形狀。
  - 不可將同一塊軌道的兩端直接相接。
- **核心任務：** 依據每組測資中各塊軌道的接頭組成，判斷是否存在一種連接方式能將全部軌道接成單一合法迴圈。

## 3. 解題思路與策略

### 初始想法

- **第一版（課堂初版 `3_11586_onClass.cpp`）：** 一開始直接統計整行字串中 `'M'` 與 `'F'` 各自出現的總次數 `m` 與 `f`，誤以為只要 `m % 2 == 0 && f % 2 == 0` 就能接成迴圈。這個條件與題目本質不符：
  1. 奇數塊標準軌道（例如三塊 `MF MF MF`）明明可以頭尾相接成一個迴圈，但 `m = 3`、`f = 3` 皆為奇數，會被誤判為 `NO LOOP`。
  2. 若 `M` 與 `F` 數量不等但恰好皆為偶數（例如 `MM MM` 的 `m = 4, f = 0` 或 `MM MM FF` 的 `m = 4, f = 2`），根本無法全數配對，卻會被誤判為 `LOOP`。
- **第二版（課堂第二版 `3_11586_v2_onClass.cpp`）：** 改用 `stringstream` 以空白切分每塊軌道，並統計 `MM`、`MF`、`FF` 三種塊數，接著在 `MM != FF` 時判斷 `MM == FF + MF` 或 `FF == MM + MF`。這版有三個問題：
  1. 解析時完全漏掉 `FM`，導致像 `FM` 這類軌道沒有被計數。
  2. 誤把 `MF` 當成可以彌補 `MM` 與 `FF` 差距的軌道，導致像 `MM MF`（共 `3` 個 `M`、`1` 個 `F`）被誤判為 `LOOP`。
  3. 當 `MM == FF` 時無條件輸出 `LOOP`，忽略了「不可將同一塊軌道的兩端相接」的規定，導致單一塊 `MF`（或 `FM`）被誤判為 `LOOP`。

### 最終策略

- 改回直接累計整組測資的公接頭總數 `countM` 與母接頭總數 `countF`，並在 `stringstream` 切分時完整處理 `MM`、`MF`、`FM`、`FF` 四種字串，最後以 `countM == countF && countM > 1 && countF > 1` 判定是否輸出 `LOOP`。
- **必要條件（接頭守恆）：** 要將所有軌道接成沒有死路與分岔的迴圈，每建立一個接點就會同時消耗 `1` 個 `M` 與 `1` 個 `F`，因此整組軌道的公母接頭總數必須相等，即 `countM == countF`。若改用四種塊數展開，等式為 $2 \cdot \text{MM} + \text{MF} + \text{FM} = 2 \cdot \text{FF} + \text{MF} + \text{FM}$，兩邊消去 `MF + FM` 後即等價於 `MM == FF`；每多加一塊 `MF` 或 `FM` 都會讓 `M` 與 `F` 同時加 `1`，不會改變兩者的差值。
- **邊界條件（至少兩塊軌道）：** 每塊軌道有 `2` 個接頭，若有 `n` 塊軌道則共有 `2n` 個接頭。當 `countM == countF` 成立時，`M` 與 `F` 平分這 `2n` 個接頭，各自恰好等於 `n`。由於題目明定不可將同一塊軌道的兩端相接，合法迴圈至少需要 `2` 塊軌道（`n >= 2`），在 `countM == countF` 的前提下嚴格等價於 `countM > 1`，因此能精確擋掉單一塊 `MF` 或 `FM`（`countM = 1, countF = 1`）。
- **充分性（單一迴圈構造法）：** 當 `countM == countF`（亦即 `MM == FF`）且 `n >= 2` 時，必定能接成單一迴圈：
  1. 先將每一塊 `MM` 與一塊 `FF` 配對相接（`MM` 接 `FF`），中間接點抵銷後，露出的一端為 `M`、另一端為 `F`，可視為一組等效的 `MF` 複合軌道。
  2. 化簡後所有元件皆可視為 `MF`（`FM` 反向即同為一公一母），直接依序頭尾相接即可構成單一封閉迴圈。即使原測資僅有 `MM FF`、化簡後看似只有一組複合 `MF`，實體上兩端仍分屬兩塊不同軌道，並未違反自連限制。
  3. 若在任意接法下先形成多個互不相連的小迴圈，因每個小迴圈的任一接點皆為 `M` 接 `F`，只要在兩個小迴圈各拆開一處接點並將露出的 `M` 與 `F` 交叉相接，即可合併為單一大迴圈。

### 複雜度分析

- **時間複雜度：** 設單組測資字串長度為 $L$、軌道塊數為 $n$（$1 \le n \le 50$）。`getline` 讀入整行與 `stringstream` 逐塊切分比對皆為 $O(L)$，因每塊固定 2 字元與空白分隔，亦即 $O(n)$；若有 $T$ 組測資，總時間複雜度為 $O(T \cdot L)$。
- **空間複雜度：** $O(L)$，主要用於儲存單行字串 `input` 與 `stringstream` 緩衝區；其餘 `countM`、`countF`、`temp` 皆為 $O(1)$ 空間。
- **為何符合限制：** 題目保證每組測資最多只有 `50` 塊軌道，每行字元數極少，線性時間與空間開銷極小，能在評測時間與記憶體限制內輕鬆完成並獲得 Accepted。

## 4. 虛擬碼

```text
START
Read caseNum
Ignore one newline character after caseNum

WHILE caseNum > 0:
    caseNum <- caseNum - 1
    countM <- 0
    countF <- 0

    Read one full line into input
    Create stringstream ss from input

    WHILE read token temp from ss succeeds:
        IF temp == "MM" THEN
            countM <- countM + 2
        ELSE IF temp == "MF" THEN
            countM <- countM + 1
            countF <- countF + 1
        ELSE IF temp == "FM" THEN
            countM <- countM + 1
            countF <- countF + 1
        ELSE IF temp == "FF" THEN
            countF <- countF + 2

    IF countM == countF AND countM > 1 AND countF > 1 THEN
        Print "LOOP\n"
    ELSE
        Print "NO LOOP\n"
END
```

## 5. 失敗程式碼與正確程式碼對照

### 失敗程式碼（階段一：課堂初版 `3_11586_onClass.cpp`）

```cpp
#include <iostream>
#include <string>

using namespace std;

int main()
{
	int caseNum = 0;
	string input;

	cin >> caseNum;
	cin.ignore();
	while (caseNum--)
	{
		int m = 0;
		int f = 0;

		getline(cin, input);

		for (int i = 0; i < input.size(); i++)
		{
			if (input[i] == 'M')
				m++;
			else if (input[i] == 'F')
				f++;
		}

		if (m % 2 == 0 && f % 2 == 0)
			cout << "LOOP\n";
		else
			cout << "NO LOOP\n";
	}
}
```

**階段一失敗原因：**

- **直接技術原因：** 第 28 行誤將形成迴圈的條件寫成 `m % 2 == 0 && f % 2 == 0`，只檢查 `M` 與 `F` 是否皆為偶數，既未要求兩者數量相等，也誤排除了奇數塊的合法迴圈。
- **可重現失敗輸入：**
  1. 輸入 `MF MF MF`（`m = 3, f = 3`）：三塊軌道可頭尾相接成單一迴圈，正確應為 `LOOP`，但初版因 `m`、`f` 為奇數而輸出 `NO LOOP`。
  2. 輸入 `MM MM`（`m = 4, f = 0`）或 `MM MM FF`（`m = 4, f = 2`）：公母接頭數量不等，正確應為 `NO LOOP`，但初版因兩者皆為偶數而誤輸出 `LOOP`。

### 失敗程式碼（階段二：課堂第二版 `3_11586_v2_onClass.cpp`）

```cpp
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main()
{
	int caseNum = 0;
	string input;

	cin >> caseNum;
	cin.ignore();
	while (caseNum--)
	{
		int MM = 0;
		int MF = 0;
		int FF = 0;
		string temp;

		getline(cin, input);
		stringstream ss(input);
		while (ss >> temp)
		{
			if (temp == "MM")
				MM++;
			else if (temp == "MF")
				MF++;
			else if (temp == "FF")
				FF++;
		}

		if (MM != FF)
		{
			if (MM == FF + MF)
				cout << "LOOP\n";
			else if (FF == MM + MF)
				cout << "LOOP\n";
			else
				cout << "NO LOOP\n";
		}
		else
			cout << "LOOP\n";
	}
}
```

**階段二失敗原因：**

- **直接技術原因：**
  1. 第 25 到 30 行只比對 `"MM"`、`"MF"`、`"FF"`，完全漏掉 `"FM"`。
  2. 第 35 與 37 行寫出 `MM == FF + MF` 與 `FF == MM + MF`，誤以為 `MF` 能抵銷 `MM` 與 `FF` 的數量差。
  3. 第 42 到 43 行在 `MM == FF` 時無條件輸出 `LOOP`，未檢查軌道總數是否至少為 `2`。
- **可重現失敗輸入：**
  1. 輸入 `MM MF`（`MM = 1, MF = 1, FF = 0`）：實際有 `3` 個 `M` 與 `1` 個 `F`，接完第一個接點後剩下兩個 `M` 無法相接，正確應為 `NO LOOP`，但第 35 行 `1 == 0 + 1` 成立而誤輸出 `LOOP`。
  2. 輸入單一塊 `MF`（`MM = 0, MF = 1, FF = 0`）：題目禁止同一塊軌道兩端自連，正確應為 `NO LOOP`，但因 `MM == FF` 進入 `else` 而誤輸出 `LOOP`。
  3. 輸入範例第二筆 `FM FF MF MM`：迴圈結束後 `MM = 1, MF = 1, FF = 1`，`FM` 被完全漏算，僅因 `MM == FF` 碰巧輸出 `LOOP`。

### 正確程式碼（最終通過版 `3_11586_afterClass.cpp`）

```cpp
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main()
{
	int caseNum = 0;
	string input;

	cin >> caseNum;
	cin.ignore();
	while (caseNum--)
	{
        int countM = 0;
        int countF = 0;
		string temp;

		getline(cin, input);
		stringstream ss(input);
		while (ss >> temp)
		{
			if (temp == "MM")
            {
                countM += 2;
            }
			else if (temp == "MF")
			{	
                countM++;
                countF++;
            }
            else if (temp == "FM")
            {        
                countM++;
                countF++;
            }
			else if (temp == "FF")
			{	
                countF += 2;
            }
		}

		if (countM == countF && countM > 1 && countF > 1)
        {
            cout << "LOOP\n";
        }
        else
        {
            cout << "NO LOOP\n";
        }
	}
}
```

**正確原因：**

- 第 24 到 41 行完整涵蓋 `"MM"`、`"MF"`、`"FM"`、`"FF"` 四種軌道，精確累計整組測資的公母接頭總數 `countM` 與 `countF`。
- 第 44 行同時檢查接頭守恆（`countM == countF`）與至少兩塊軌道（`countM > 1 && countF > 1`，因 `2n` 個接頭平分後各為 `n`，大於 `1` 即代表 `n >= 2`）。
- 代入所有先前失敗的反例：`MF MF MF` 得 `countM = 3, countF = 3` 輸出 `LOOP`；`MM MM` 得 `countM = 4, countF = 0` 輸出 `NO LOOP`；`MM MF` 得 `countM = 3, countF = 1` 輸出 `NO LOOP`；單塊 `MF` 得 `countM = 1, countF = 1` 輸出 `NO LOOP`，全部符合正確答案並獲得 Accepted。

## 6. 測試證據

以下測試表依題目範例、程式碼靜態推導與線上評測結果整理（未於本機重新編譯執行實測）：

| 測試類別 | 輸入摘要 | 預期結果 | 實際結果 | 測試目的 |
|---|---|---|---|---|
| 一般案例（題目範例） | 4 組範例：`MF MF`、`FM FF MF MM`、`MM FF`、`MF MF MF MF FF` | 依序為 `LOOP`、`LOOP`、`LOOP`、`NO LOOP` | 靜態推導得 `(2, 2)`、`(4, 4)`、`(2, 2)`、`(4, 6)`，輸出與預期完全一致（線上評測 Accepted） | 驗證題目四組範例與 `FM` 正確計數 |
| 一般案例（奇數塊與不平衡反例） | `MF MF MF` 與 `MM MF` | `LOOP` 與 `NO LOOP` | 靜態推導：`MF MF MF` 得 `countM = 3, countF = 3` 輸出 `LOOP`；`MM MF` 得 `countM = 3, countF = 1` 輸出 `NO LOOP` | 驗證第一版奇偶誤判與第二版 `MM == FF + MF` 錯誤均已修正 |
| 邊界案例（單一軌道） | `MF`、`FM`、`MM`、`FF`（各 1 塊） | 全部為 `NO LOOP` | 靜態推導：`MF` 與 `FM` 皆得 `(1, 1)` 因 `countM > 1` 不成立而輸出 `NO LOOP`；`MM` 得 `(2, 0)`、`FF` 得 `(0, 2)` 皆輸出 `NO LOOP` | 驗證不可自連的 `n = 1` 下界條件 |
| 極端案例（混合多塊與最大長度） | 多組 `MM`、`FF`、`MF`、`FM` 混排（如 25 塊 `MM` + 25 塊 `FF`，或 50 塊 `MF`） | `LOOP` | 靜態推導：`25` 塊 `MM` 配 `25` 塊 `FF` 得 `(50, 50)`、`50` 塊 `MF` 得 `(50, 50)`，皆滿足 `countM == countF && countM > 1` 輸出 `LOOP` | 驗證題目上限 `n = 50` 與多類型軌道混排時無溢位且判定正確 |
| 壓力情境（理論評估） | 多組測資且每組皆為最大長度 `n = 50` 塊軌道 | 於時間與記憶體限制內輸出正確結果 | 單組掃描長度約 150 字元以內，時間 $O(T \cdot L)$、空間 $O(L)$，已通過線上評測全部隱藏測資 | 驗證最大測資規模下的時間與空間可行性 |

**初始失敗案例說明：** 第一版在 `MF MF MF` 誤輸出 `NO LOOP`、在 `MM MM` 誤輸出 `LOOP`；第二版在 `MM MF` 與單塊 `MF` 皆誤輸出 `LOOP`，且漏計 `FM`。最終版改為完整統計 `countM` 與 `countF` 並加上 `countM > 1` 條件後，完全解決前述所有失敗情境。

## 7. 差異分析與反思

### 關鍵差異

| 項目 | 失敗程式碼 | 正確程式碼 |
|---|---|---|
| 邏輯 | 第一版誤以 `m % 2 == 0 && f % 2 == 0` 判斷；第二版漏計 `FM` 且誤寫 `MM == FF + MF` 與 `FF == MM + MF` | 完整解析 `MM`、`MF`、`FM`、`FF` 四種軌道並累計 `countM`、`countF`，以接頭守恆 `countM == countF` 作為核心條件 |
| 邊界條件 | 第一版誤殺奇數塊合法迴圈且放過 `M != F` 的偶數測資；第二版未擋掉單塊 `MF`／`FM` 自連 | 透過 `countM > 1` 嚴格等價於 `n >= 2`，正確排除單塊軌道同時保留 `MM FF` 等兩塊合法測資 |
| 輸出處理 | 輸出格式正確（`LOOP\n`／`NO LOOP\n`），但多類測資邏輯誤判導致 Wrong Answer | 所有合法與非法情境輸出皆與題目規格一致，獲得 Accepted |
| 複雜度 | 第一版與第二版皆為時間 $O(L)$、空間 $O(L)$ | 時間 $O(L)$、空間 $O(L)$（修正邏輯不增加漸進複雜度） |
| 程式碼品質 | 第一版結構精簡但條件錯誤；第二版條件分支繁雜且漏掉 `FM` | 四種軌道分支齊全且語意清楚；仍有 `countM > 1 && countF > 1` 條件重複與 Tab／空白混排細節可精簡 |

### 反思

- **根本原因：** 課堂撰寫時沒有先從「每個接點消耗一公一母」建立數學不變量，而是憑直覺猜測偶數條件或湊出 `MM == FF + MF` 的關係式；同時審題時忽略了題目最後一句「不可將同一塊軌道的兩端相接」，以及資料可能同時包含 `MF` 與 `FM` 兩種寫法。
- **學到的教訓：** 遇到組合構造題應先列出必要條件（接頭守恆）與最小反例（單塊 `MF`、兩塊 `MM MF`、三塊 `MF MF MF`），並思考如何把所有情況化簡為可構造的結構（將 `MM` 與 `FF` 配對化簡為等效 `MF`，以及拆開接點合併多個小迴圈），就能同時確認條件的必要性與充分性，不必靠試誤寫複雜分支。
- **後續行動：**
  - **審題與反例檢查：** 寫程式前先逐句確認題目的特殊限制（如自連禁止與輸入所有可能字元組合），並固定以最小規模測資（`n = 1, 2, 3`）手算驗證條件。
  - **條件式精簡：** 在 `countM == countF` 已成立的情況下，`countM > 1 && countF > 1` 中的第二個比較多餘，可簡化為 `countM == countF && countM > 1`。
  - **演算法與解析精簡：** 因每塊軌道必為兩個字元且僅含 `'M'` 與 `'F'`，可直接遍歷 `input` 字串統計 `'M'` 與 `'F'` 出現次數，省去 `stringstream` 與四個字串比對分支；或改以 `MM == FF` 搭配總塊數 `>= 2` 判斷。
  - **程式碼品質：** 統一 `3_11586_afterClass.cpp` 中混用的 Tab 與空白縮排，提升整體版面一致性。

## 8. AI 使用聲明

- AI 工具僅用於輔助學習，例如透過提問引導排查錯誤、釐清觀念與整理報告內容。
- 本人已獨立理解問題原因、完成程式碼修改、通過線上評測驗證，並審閱確認本報告的反思內容。

### AI 使用紀錄

| 題號／題目名稱 | 使用的 AI 工具 | 使用方式 | 獨立完成的驗證 |
|---|---|---|---|
| UVa 11586 / Train Tracks | Antigravity（搭配 [janestreet/agent_skills: Agent skills](https://github.com/janestreet/agent_skills) 的 `socratic-tutor` 技能） | 在除錯對話中以 4 題診斷與蘇格拉底式提問，引導代入 `MF MF MF`、`MM MF`、單塊 `MF` 與 `FM FF MF MM` 排查兩版程式錯誤，推導接頭守恆、`n >= 2` 與 `countM > 1` 等價性、單一迴圈構造法與合併法，最後補充 `MM == FF` 的代數化簡說明 | 自行修正並完成 `3_11586_afterClass.cpp`、提交線上評測確認獲得 Accepted，並獨立推導出 `MM` 配 `FF` 化簡法、拆開接點合併迴圈與 `2n` 接頭平分證明 |
| UVa 11586 / Train Tracks | Antigravity | 協助依 `README_template.md` 與 `11501_CI001` 技能規範整理本份繁體中文檢討報告草稿 | 自行審閱實作計畫並確認題目資訊、三階段程式碼對照、英文虛擬碼、除錯歷程與反思內容皆與實際過程一致 |

## 9. 最終複查清單

提交前請逐項確認：

- [ ] 題目資訊、原始碼連結與提交結果皆正確無誤。
- [ ] 題目描述與反思皆以自己的話撰寫。
- [ ] 解題策略、虛擬碼與複雜度分析與最終程式碼一致。
- [ ] 失敗程式碼說明已指出可重現的失敗案例或清楚交代不完整之處。
- [ ] 測試表格已包含一般案例、邊界案例與極端案例的佐證內容。
- [ ] AI 使用紀錄完整且準確。
