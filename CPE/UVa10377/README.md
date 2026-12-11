# 程式碼檢討報告：UVa 10377 - Maze Traversal

## 1. 題目資訊

- **平台：** UVa
- **題號：** 10377
- **題目名稱：** Maze Traversal
- **題目連結：** [PDF](https://onlinejudge.org/external/103/10377.pdf)
- **語言與版本：** C++
- **提交結果：** Wrong Answer -> Presentation Error -> Accepted
- **原始碼（初始／失敗版）：** [10377_v1.cpp](./10377_v1.cpp)
- **原始碼（最終／通過版）：** [10377_v2.cpp](./10377_v2.cpp)
- **檢討日期：** 2026-12-10

## 2. 用自己的話描述題目

- **輸入：** 第一行是一個正整數，代表接下來有幾組測試資料，後方接著一行空白行，相鄰兩組測資之間也各有一行空白行。每組測資包含：
  1. 一行兩個整數，代表迷宮的列數與行數（兩者皆不超過 `60`）。
  2. 接著依序給出對應列數的迷宮地圖，每列包含與行數相同的字元並以換行結束，空白字元 `' '` 代表可通行的通道，星號 `'*'` 代表牆壁。
  3. 迷宮後方一行給出兩個整數，代表機器人的 1-based 初始列號與行號；機器人初始一律面朝北（`N`，朝向第 1 列）。
  4. 剩餘內容為機器人的操作指令，可能跨越多行且中間可夾雜任意數量的空白字元；合法指令包含 `R`（順時針右轉 90 度）、`L`（逆時針左轉 90 度）、`F`（往目前朝向前進一格，若前方為牆壁則停在原地）與 `Q`（結束該組測資並輸出目前狀態）。
- **預期輸出：** 每組測資輸出一行，包含機器人最終的列號、行號與面向字元（`N`、`W`、`S`、`E` 之一），彼此以單一空白分隔。相鄰兩組測資的輸出之間必須以單一空白行分隔，最後一組測資後方不可多印空白行。
- **主要規則與限制：**
  - 迷宮列數與行數最大皆為 `60`，且迷宮不一定存在出口。
  - 遇到牆壁或無法前進時，機器人忽略該次 `F` 指令並維持原位置與原方向。
  - 一旦讀到 `Q` 便立即停止該組測資的模擬並輸出結果。
- **核心任務：** 依據給定的迷宮配置、初始位置與跨行指令流，正確模擬機器人的轉向與移動，並嚴格依照多筆測資的空白行規範輸出最終座標與面向。

## 3. 解題思路與策略

### 初始想法

- **考場初版與對調版（`10377_v1.cpp`）：** 讀入迷宮時選擇以 1-based 索引（`1` 到 `rowNum`、`1` 到 `colNum`）儲存，使座標與題目敘述一致。在方向控制上，為避免對四個面向分別撰寫 `L` 與 `R` 共 8 個 `if-else` 分支，最初嘗試用角度變數 `degree`（初始設為 `180`）加減 `90`，並在收到 `F` 時以 `cos`、`sin` 搭配 `PI = acos(-1)` 計算位移向量 `dirX` 與 `dirY`。
- **遭遇的風險與問題：**
  1. **座標系與三角函數錯配：** 矩陣座標的 Y 軸向下（往北為 `dirY = -1`），考場初版寫成 `dirX = cos(180°) = -1`、`dirY = sin(180°) = 0`，導致還沒轉向就先往西走；對調為 `dirX = sin(...)`、`dirY = cos(...)` 後，雖然 `180°` 時朝北，但收到 `R` 使 `degree` 變為 `270°` 時 `sin(270°) = -1` 變成朝西而非朝東，左右完全翻轉。
  2. **浮點數轉型截斷陷阱：** `sin` 與 `cos` 回傳 `double`，因浮點數誤差可能得到 `0.99999999999999989` 或 `-0.99999999999999989`，直接存入 `int` 會向零截斷為 `0`，導致機器人原地不動且最終方向輸出成初始空白字元 `' '`。
  3. **狀態更新時機錯誤：** `dirX` 與 `dirY` 僅在收到 `F` 指令時才重新計算，若機器人只收到轉向指令就結束（例如 `RQ`），輸出會沿用舊的方向向量。
  4. **缺少邊界檢查與格式瑕疵：** 直接存取 `maze.at(rowPos).at(colPos)` 未檢查越界，且程式殘留印出迷宮的 debug 輸出，每筆測資結尾亦固定輸出 `"\n\n"`，違反最後一筆不可多印空行的規定。

### 最終策略

- **整數方向編號與查表陣列：** 捨棄角度與三角函數，改用順時針整數索引 `dIndex`（`0, 1, 2, 3` 依序代表 `N, E, S, W`），搭配三個固定長度查表陣列：
  - `dChar[4] = {'N', 'E', 'S', 'W'}`
  - `dRow[4] = {-1, 0, 1, 0}`
  - `dCol[4] = {0, 1, 0, -1}`
- **無負數陷阱的模運算轉向：** 收到 `R` 時執行 `dIndex = (dIndex + 1) % 4`；收到 `L` 時因 C++ 的 `(-1) % 4` 會保留負號得到 `-1`，利用四方向中「左轉 1 次等價於右轉 3 次」的性質寫成 `dIndex = (dIndex + 3) % 4`。此設計在收到 `R` 或 `L` 當下即更新 `dIndex`，徹底解決僅轉向未移動時方向不同步的問題。
- **1-based 邊界檢查與候選座標試算：** 撰寫 `isRowColValid(rowNum, colNum, rowPos, colPos)` 檢查 `1 <= rowPos <= rowNum` 與 `1 <= colPos <= colNum`（修正中途一度慣性寫成 `< 0` 的 0-based 邊界疏漏）。收到 `F` 時先試算 `nextRow = rowPos + dRow[dIndex]` 與 `nextCol = colPos + dCol[dIndex]`，利用 `&&` 短路求值先確認座標合法再檢查 `maze.at(nextRow).at(nextCol) != '*'`，兩者皆成立才更新 `rowPos` 與 `colPos`。
- **多筆測資空白行控制：** 外層迴圈使用 `while (caseNum--)`，進入迴圈體時 `caseNum` 已先行遞減 `1`，代表「尚餘的測資筆數」；因此改以 `if (caseNum > 0)` 控制輸出測資間的分隔空白行，確保最後一筆測資後不額外換行。

### 複雜度分析

- **時間複雜度：** 設測資組數為 $T$，單組測資迷宮列數為 $R$、行數為 $C$（$1 \le R, C \le 60$），單組指令區總字元數為 $L$。讀入並建置迷宮需 $O(R \cdot C)$，逐字元掃描指令並以 $O(1)$ 查表更新狀態需 $O(L)$，總時間複雜度為 $O(T \cdot (R \cdot C + L))$。
- **空間複雜度：** $O(R \cdot C + M)$，其中 $O(R \cdot C)$ 用於儲存 `(rowNum + 1) x (colNum + 1)` 的 `maze` 二維向量，$M$ 為單行輸入字串 `line` 的最大長度；方向查表陣列與座標變數皆為 $O(1)$。
- **為何符合限制：** 題目限制 $R, C \le 60$，單組迷宮最多僅 `3600` 格，且每道指令皆為常數時間查表與算術運算，遠低於 3000 ms 的時間限制與記憶體上限。

## 4. 虛擬碼

```text
FUNCTION isRowColValid(rowNum, colNum, rowPos, colPos):
    IF rowPos < 1 OR rowPos > rowNum THEN
        RETURN false
    ELSE IF colPos < 1 OR colPos > colNum THEN
        RETURN false
    RETURN true
END FUNCTION

START
Read caseNum
Ignore one newline character after caseNum
Read blank line into line

WHILE caseNum > 0:
    caseNum <- caseNum - 1
    Read rowNum, colNum
    Ignore one newline character
    Create 2D array maze of size (rowNum + 1) x (colNum + 1)

    FOR row FROM 1 TO rowNum:
        Read full line into line
        FOR col FROM 1 TO colNum:
            maze[row][col] <- line[col - 1]

    Read rowPos, colPos
    Set dChar <- {'N', 'E', 'S', 'W'}
    Set dRow  <- {-1, 0, 1, 0}
    Set dCol  <- {0, 1, 0, -1}
    Set dIndex <- 0

    WHILE read full line into line succeeds:
        Set isQuit <- false
        FOR i FROM 0 TO length(line) - 1:
            IF line[i] == 'Q' THEN
                isQuit <- true
                BREAK
            ELSE IF line[i] == 'R' THEN
                dIndex <- (dIndex + 1) mod 4
            ELSE IF line[i] == 'L' THEN
                dIndex <- (dIndex + 3) mod 4
            ELSE IF line[i] == 'F' THEN
                nextRow <- rowPos + dRow[dIndex]
                nextCol <- colPos + dCol[dIndex]
                IF isRowColValid(rowNum, colNum, nextRow, nextCol) == true AND maze[nextRow][nextCol] != '*' THEN
                    rowPos <- nextRow
                    colPos <- nextCol
        IF isQuit == true THEN
            BREAK

    Print rowPos, " ", colPos, " ", dChar[dIndex], "\n"
    IF caseNum > 0 THEN
        Print "\n"
END
```

## 5. 失敗程式碼與正確程式碼對照

### 失敗程式碼（階段一：考場初版 `10377_v1.cpp`，取自除錯對話紀錄）

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

const double PI = acos(-1);

int main()
{
    int caseNum = 0;
    string line;

    cin >> caseNum;
    cin.ignore();
    getline(cin, line); // blank line
    while (caseNum--)
    {
        int rowNum = 0, colNum = 0;

        cin >> rowNum >> colNum;
        cin.ignore();
        vector< vector<char> > maze(rowNum + 1, vector<char>(colNum + 1) ); // recording maze from 1
        
        for (int row = 1; row <= rowNum; row++)
        {
            getline(cin, line);
            for(int col = 1; col <= colNum; col++)
            {
                maze.at(row).at(col) = line.at(col - 1);
                cout << maze[row][col]; // debug
            }
            cout << "\n"; // debug
        }

        int rowPos = 0, colPos = 0;

        // Initially the robot will be facing North
        int dirX = 0;
        int dirY = -1;
        int degree = 180;

        cin >> rowPos >> colPos;
        cin.ignore();
        while (getline(cin, line))
        {
            bool isQuit = false;
            for (int i = 0; i < line.size(); i++)
            {
                if (line.at(i) == 'R')
                {
                    degree += 90;
                }
                else if (line.at(i) == 'L')
                {
                    degree -= 90;
                }
                else if (line.at(i) == 'F')
                {
                    dirX = cos(degree * (PI / 180) );
                    dirY = sin(degree * (PI / 180) );
                    rowPos += dirY;
                    colPos += dirX;
                    if (maze.at(rowPos).at(colPos) == '*')
                    {
                        rowPos -= dirY;
                        colPos -= dirX;
                    }
                }
                else if (line.at(i) == 'Q')
                {
                    isQuit = true;
                    break;
                }
            }
            if (isQuit == true)
                break;
        }

        cout << rowPos << " " << colPos << " ";
        char orientation = ' ';
        if (dirX == 1)
            orientation = 'E';
        else if (dirX == -1)
            orientation = 'W';
        else if (dirY == 1)
            orientation = 'S';
        else if (dirY == -1)
            orientation = 'N';
        cout << orientation << "\n\n";
    }
}
```

**階段一失敗原因：**

- **直接技術原因：**
  1. 第 42 行與第 61 到 62 行以 `degree = 180` 代表朝北，卻寫成 `dirX = cos(180°) = -1`、`dirY = sin(180°) = 0`，與初始設定的朝北向量 `(0, -1)` 互相矛盾。
  2. `sin` 與 `cos` 的 `double` 浮點誤差值（如 `0.99999999999999989` 或 `-0.99999999999999989`）存入 `int` 會向零截斷為 `0`，導致不移動且第 82 到 90 行全不成立而印出空白字元 `' '`。
  3. `dirX` 與 `dirY` 只在遇到 `F` 時更新，純轉向指令不會更新輸出依據。
  4. 第 32 與 34 行殘留 debug 輸出，第 65 行未做越界檢查，且第 91 行固定輸出 `"\n\n"` 導致最後一筆測資多出空白行。
- **可重現失敗輸入：**
  1. 起始位置 `(2, 4)` 朝北，指令為 `FQ`：執行 `F` 時算出 `dirX = -1, dirY = 0`，機器人錯誤地往西走而非往北走。
  2. 起始位置 `(2, 4)` 朝北，指令為 `RQ`：未觸發 `F`，`dirX` 與 `dirY` 仍維持初始 `(0, -1)`，錯誤輸出 `2 4 N` 而非 `2 4 E`。

### 失敗程式碼（階段二：對調三角函數版 `10377_v1.cpp`，磁碟現存檔案）

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

const double PI = acos(-1);

int main()
{
    int caseNum = 0;
    string line;

    cin >> caseNum;
    cin.ignore();
    getline(cin, line); // blank line
    while (caseNum--)
    {
        int rowNum = 0, colNum = 0;

        cin >> rowNum >> colNum;
        cin.ignore();
        vector< vector<char> > maze(rowNum + 1, vector<char>(colNum + 1) ); // recording maze from 1
        
        for (int row = 1; row <= rowNum; row++)
        {
            getline(cin, line);
            for(int col = 1; col <= colNum; col++)
            {
                maze.at(row).at(col) = line.at(col - 1);
                cout << maze[row][col]; // debug
            }
            cout << "\n"; // debug
        }

        int rowPos = 0, colPos = 0;

        // Initially the robot will be facing North
        int dirX = 0;
        int dirY = -1;
        int degree = 180;

        cin >> rowPos >> colPos;
        cin.ignore();
        while (getline(cin, line))
        {
            bool isQuit = false;
            for (int i = 0; i < line.size(); i++)
            {
                if (line.at(i) == 'R')
                {
                    degree += 90;
                }
                else if (line.at(i) == 'L')
                {
                    degree -= 90;
                }
                else if (line.at(i) == 'F')
                {
                    dirX = sin(degree * (PI / 180) );
                    dirY = cos(degree * (PI / 180) );
                    rowPos += dirY;
                    colPos += dirX;
                    if (maze.at(rowPos).at(colPos) == '*')
                    {
                        rowPos -= dirY;
                        colPos -= dirX;
                    }
                }
                else if (line.at(i) == 'Q')
                {
                    isQuit = true;
                    break;
                }
            }
            if (isQuit == true)
                break;
        }

        cout << rowPos << " " << colPos << " ";
        char orientation = ' ';
        if (dirX == 1)
            orientation = 'E';
        else if (dirX == -1)
            orientation = 'W';
        else if (dirY == 1)
            orientation = 'S';
        else if (dirY == -1)
            orientation = 'N';
        cout << orientation << "\n\n";
    }
}
```

**階段二失敗原因：**

- **直接技術原因：** 將第 61 到 62 行對調為 `dirX = sin(...)`、`dirY = cos(...)` 後，`degree = 180` 雖然對應 `(0, -1)` 朝北，但收到 `R` 使 `degree` 增為 `270` 時，`sin(270°) = -1`、`cos(270°) = 0`，機器人實際上轉成朝西而非朝東，左右轉向完全顛倒。此外，浮點數向零截斷、`dirX`/`dirY` 僅於 `F` 更新、殘留 debug 輸出與結尾多印空行等問題仍未解決。
- **可重現失敗輸入：** 輸入題目範例測資，本版實際輸出錯誤的 `5 4 E`（且夾雜迷宮 debug 輸出與多餘空行），而非正確答案 `5 6 W`。

### 失敗程式碼（階段三：改用查表但漏讀起始座標版 `10377_v2.cpp`，取自除錯對話紀錄）

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

bool isRowColValid(int rowNum, int colNum, int rowPos, int colPos)
{
    if (rowPos < 0 || rowPos > rowNum)
        return false;
    else if (colPos < 0 || colPos > colNum)
        return false;
    return true;
}

int main()
{
    int caseNum = 0;
    string line;

    cin >> caseNum;
    cin.ignore();
    getline(cin, line); // blank line
    while (caseNum--)
    {
        int rowNum = 0, colNum = 0;

        cin >> rowNum >> colNum;
        cin.ignore();
        vector< vector<char> > maze(rowNum + 1, vector<char>(colNum + 1) ); // recording maze from 1
        
        for (int row = 1; row <= rowNum; row++)
        {
            getline(cin, line);
            for(int col = 1; col <= colNum; col++)
            {
                maze.at(row).at(col) = line.at(col - 1);
                //cout << maze[row][col]; // debug
            }
            //cout << "\n"; // debug
        }

        int rowPos = 0, colPos = 0;

        // Initially the robot will be facing North
        char dChar[4] = {'N', 'E', 'S', 'W'};
        int dRow[4] = {-1, 0, 1, 0};
        int dCol[4] = {0, 1, 0, -1};
        int dIndex = 0;

        while (getline(cin, line))
        {
            bool isQuit = false;
            for (int i = 0; i < line.size(); i++)
            {
                if (line.at(i) == 'Q')
                {
                    isQuit = true;
                    break;
                }
                else if (line.at(i) == 'R')
                {
                    dIndex = (dIndex + 1) % 4;
                }
                else if (line.at(i) == 'L')
                {
                    // 「左轉 1 次」等價於「右轉 3 次」
                    dIndex = (dIndex + 3) % 4;
                }
                else if (line.at(i) == 'F')
                {
                    rowPos += dRow[dIndex];
                    colPos += dCol[dIndex];
                    if (isRowColValid(rowNum, colNum, rowPos, colPos) == false || maze.at(rowPos).at(colPos) == '*')
                    {
                        rowPos -= dRow[dIndex];
                        colPos -= dCol[dIndex];
                    }
                }
            }
            if (isQuit == true)
                break;
        }

        cout << rowPos << " " << colPos << " " << dChar[dIndex] << "\n";
        if (caseNum > 1)
            cout << "\n";
    }
}
```

**階段三失敗原因：**

- **直接技術原因：**
  1. 第 44 行宣告 `int rowPos = 0, colPos = 0;` 後，漏寫 `cin >> rowPos >> colPos;`，導致起始座標停留在 `(0, 0)`，原本的起始座標行（如 `2 4`）則被第 52 行的指令 `getline` 吃掉並忽略。
  2. 第 10 與 12 行的 `isRowColValid` 誤寫成 `rowPos < 0` 與 `colPos < 0`，與 1-based 儲存的迷宮不一致，允許機器人移動到未存入地圖字元的第 `0` 列與第 `0` 行（內容為預設 `'\0'`，不為 `'*'`），使撞牆檢查看似失效。
  3. 第 87 行的 `if (caseNum > 1)` 搭配第 25 行的 `while (caseNum--)` 會少印一組空白行。
- **可重現失敗輸入：** 輸入題目範例測資，機器人從 `(0, 0)` 開始在第 `0` 列／行區域內移動且沒有正確撞牆，結果完全錯誤。

### 失敗程式碼（階段四：補讀起始座標但格式錯誤版 `10377_v2.cpp`，取自除錯對話紀錄）

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

bool isRowColValid(int rowNum, int colNum, int rowPos, int colPos)
{
    if (rowPos < 0 || rowPos > rowNum)
        return false;
    else if (colPos < 0 || colPos > colNum)
        return false;
    return true;
}

int main()
{
    int caseNum = 0;
    string line;

    cin >> caseNum;
    cin.ignore();
    getline(cin, line); // blank line
    while (caseNum--)
    {
        int rowNum = 0, colNum = 0;

        cin >> rowNum >> colNum;
        cin.ignore();
        vector< vector<char> > maze(rowNum + 1, vector<char>(colNum + 1) ); // recording maze from 1
        
        for (int row = 1; row <= rowNum; row++)
        {
            getline(cin, line);
            for(int col = 1; col <= colNum; col++)
            {
                maze.at(row).at(col) = line.at(col - 1);
                //cout << maze[row][col]; // debug
            }
            //cout << "\n"; // debug
        }

        int rowPos = 0, colPos = 0;
        cin >> rowPos >> colPos;

        // Initially the robot will be facing North
        char dChar[4] = {'N', 'E', 'S', 'W'};
        int dRow[4] = {-1, 0, 1, 0};
        int dCol[4] = {0, 1, 0, -1};
        int dIndex = 0;

        while (getline(cin, line))
        {
            bool isQuit = false;
            for (int i = 0; i < line.size(); i++)
            {
                if (line.at(i) == 'Q')
                {
                    isQuit = true;
                    break;
                }
                else if (line.at(i) == 'R')
                {
                    dIndex = (dIndex + 1) % 4;
                }
                else if (line.at(i) == 'L')
                {
                    // 「左轉 1 次」等價於「右轉 3 次」
                    dIndex = (dIndex + 3) % 4;
                }
                else if (line.at(i) == 'F')
                {
                    rowPos += dRow[dIndex];
                    colPos += dCol[dIndex];
                    if (isRowColValid(rowNum, colNum, rowPos, colPos) == false || maze.at(rowPos).at(colPos) == '*')
                    {
                        rowPos -= dRow[dIndex];
                        colPos -= dCol[dIndex];
                    }
                }
            }
            if (isQuit == true)
                break;
        }

        cout << rowPos << " " << colPos << " " << dChar[dIndex] << "\n";
        if (caseNum > 1)
            cout << "\n";
    }
}
```

**階段四失敗原因：**

- **直接技術原因：**
  1. 第 25 行 `while (caseNum--)` 在判斷條件時便將 `caseNum` 減 `1`；因此共有 2 筆測資時，第 1 筆測資執行到第 88 行時 `caseNum` 已是 `1`，`if (caseNum > 1)` 不成立而漏印第 1 筆與第 2 筆之間的分隔空白行，提交後收到 Presentation Error。
  2. 第 10 與 12 行的 `isRowColValid` 仍為 `< 0`，對外圍有缺口的 1-based 迷宮仍存在越界走入第 `0` 列／行的隱藏風險。
- **可重現失敗輸入：** 輸入包含 2 筆測資的資料，第 1 筆與第 2 筆的輸出會緊貼成相鄰兩行、缺少中間空白行，造成 Presentation Error。

### 正確程式碼（最終通過版 `10377_v2.cpp`）

```cpp
#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool isRowColValid(int rowNum, int colNum, int rowPos, int colPos)
{
    if (rowPos < 1 || rowPos > rowNum)
        return false;
    else if (colPos < 1 || colPos > colNum)
        return false;
    return true;
}

int main()
{
    int caseNum = 0;
    string line;

    cin >> caseNum;
    cin.ignore();
    getline(cin, line); // blank line
    while (caseNum--)
    {
        int rowNum = 0, colNum = 0;

        cin >> rowNum >> colNum;
        cin.ignore();
        vector< vector<char> > maze(rowNum + 1, vector<char>(colNum + 1) ); // recording maze from 1
        
        for (int row = 1; row <= rowNum; row++)
        {
            getline(cin, line);
            for(int col = 1; col <= colNum; col++)
            {
                maze.at(row).at(col) = line.at(col - 1);
            }
        }

        int rowPos = 0, colPos = 0;
        int nextRow = 0, nextCol = 0;
        cin >> rowPos >> colPos;

        // Initially the robot will be facing North
        char dChar[4] = {'N', 'E', 'S', 'W'};
        int dRow[4] = {-1, 0, 1, 0};
        int dCol[4] = {0, 1, 0, -1};
        int dIndex = 0;

        while (getline(cin, line))
        {
            bool isQuit = false;
            for (int i = 0; i < line.size(); i++)
            {
                if (line.at(i) == 'Q')
                {
                    isQuit = true;
                    break;
                }
                else if (line.at(i) == 'R')
                {
                    dIndex = (dIndex + 1) % 4;
                }
                else if (line.at(i) == 'L')
                {
                    // 「左轉 1 次」等價於「右轉 3 次」
                    dIndex = (dIndex + 3) % 4;
                }
                else if (line.at(i) == 'F')
                {
                    nextRow = rowPos + dRow[dIndex];
                    nextCol = colPos + dCol[dIndex];
                    if (isRowColValid(rowNum, colNum, nextRow, nextCol) == true && maze.at(nextRow).at(nextCol) != '*')
                    {
                        rowPos = nextRow;
                        colPos = nextCol;
                    }
                }
            }
            if (isQuit == true)
                break;
        }

        cout << rowPos << " " << colPos << " " << dChar[dIndex] << "\n";
        if (caseNum > 0)
            cout << "\n";
    }
}
```

**正確原因：**

- 以順時針方向編號 `dIndex` 搭配 `dChar`、`dRow`、`dCol` 查表與模運算 `(dIndex + 1) % 4`、`(dIndex + 3) % 4`，完全避開三角函數座標翻轉、浮點數向零截斷與 C++ 負數取餘問題，且在轉向當下即時更新方向狀態。
- 第 86 行修正為 `if (caseNum > 0)`，在 `while (caseNum--)` 架構下精確於每兩筆測資間輸出單一空白行、最後一筆不空行，成功於線上評測獲得 Accepted。
- 通過評測後進一步完成品質與安全修正：將 `isRowColValid` 的下界修正為 `1`（對應 1-based 範圍 `1..rowNum` 與 `1..colNum`），改以 `nextRow`、`nextCol` 先試算並搭配 `&&` 短路檢查合法與非牆壁後再更新座標，並移除不再使用的 `#include <cmath>` 與註解掉的 debug 輸出。

## 6. 測試證據

以下測試表依題目範例、程式碼靜態推導與線上評測結果整理（未於本機重新編譯執行實測）：

| 測試類別 | 輸入摘要 | 預期結果 | 實際結果 | 測試目的 |
|---|---|---|---|---|
| 一般案例（題目範例） | 1 組 `7 8` 迷宮，起始 `(2, 4)` 朝北，跨行指令 `RRFLFF FFR` / `FF` / `RFFQ` | `5 6 W` | 靜態推導完全符合 `5 6 W`，線上評測 Accepted | 驗證迷宮讀入、跨行空白指令、撞牆停留與轉向移動 |
| 邊界案例（僅轉向不移動） | 起始 `(2, 4)` 朝北，指令 `RQ` 或 `LQ` | `2 4 E` 與 `2 4 W` | 靜態推導：`R` 使 `dIndex = (0 + 1) % 4 = 1` 輸出 `E`；`L` 使 `dIndex = (0 + 3) % 4 = 3` 輸出 `W` | 驗證未執行 `F` 時方向仍即時更新，以及 `dIndex = 0` 左轉無負數取餘錯誤 |
| 邊界案例（迷宮外圍缺口） | 第 1 列有通道缺口，機器人位於 `(1, c)` 朝北並執行 `FQ` | 停留於 `(1, c)`，輸出 `1 c N` | 靜態推導：`nextRow = 0`，`isRowColValid` 因 `0 < 1` 回傳 `false`，短路跳過 `maze.at(0)` 且不移動 | 驗證 1-based 下界修正（`< 1`）可安全攔截越界 |
| 極端案例（多筆測資格式） | `caseNum = 2`，連續兩組完整測資（中間以空白行分隔） | 兩行結果之間恰有 1 行空白行，第 2 筆後無多餘空白行 | 靜態推導：第 1 筆結束時 `caseNum = 1 > 0` 印出 `\n`；第 2 筆結束時 `caseNum = 0` 不印 `\n`（線上評測 Accepted） | 驗證 UVa 測資間空白行分隔規範，解決先前 Presentation Error |
| 壓力情境（理論評估） | 多組最大規模 `60 x 60` 迷宮與長序列跨行指令 | 於時間與記憶體限制內輸出正確結果 | 單組建表最多 `3600` 格、每指令 $O(1)$ 查表，時間 $O(T \cdot (R \cdot C + L))$、空間 $O(R \cdot C + M)$，已通過線上評測全部測資 | 驗證最大測資規模下的時間與空間可行性 |

**初始失敗案例說明：** 階段一在起始直接執行 `F` 時因 `cos(180°) = -1` 往西誤走，且 `RQ` 錯誤輸出 `N`；階段二在題目範例輸出錯誤的 `5 4 E`；階段三因漏讀起始座標導致機器人從 `(0, 0)` 起步；階段四在多筆測資因 `if (caseNum > 1)` 漏印空白行而得到 Presentation Error。最終版修正所有問題並通過線上評測 Accepted。

## 7. 差異分析與反思

### 關鍵差異

| 項目 | 失敗程式碼 | 正確程式碼 |
|---|---|---|
| 邏輯 | `v1` 使用角度 `degree` 與 `cos`/`sin` 轉 `int`，造成座標系翻轉、浮點截斷與僅在 `F` 更新方向；`v2` 中途漏讀起始座標 | 改用順時針整數方向索引 `dIndex` 與 `dChar`/`dRow`/`dCol` 查表，以 `(dIndex + 1) % 4` 與 `(dIndex + 3) % 4` 即時更新方向 |
| 邊界條件 | `v1` 未檢查座標邊界；`v2` 中途雖加 `isRowColValid` 卻慣性寫成 `< 0`，與 1-based 迷宮矛盾 | `isRowColValid` 嚴格檢查 `1..rowNum` 與 `1..colNum`，並先試算 `nextRow`/`nextCol` 再更新座標，避免越界存取 |
| 輸出處理 | `v1` 殘留迷宮 debug 輸出且結尾固定印 `"\n\n"`；`v2` 中途誤寫 `if (caseNum > 1)` 導致多筆測資 Presentation Error | 移除 debug 輸出，於 `while (caseNum--)` 結尾以 `if (caseNum > 0)` 精確控制測資間單一空白行 |
| 複雜度 | 皆為時間 $O(T \cdot (R \cdot C + L))$、空間 $O(R \cdot C + M)$，`v1` 額外在每次 `F` 呼叫浮點三角函數 | 維持線性時間 $O(T \cdot (R \cdot C + L))$ 與空間 $O(R \cdot C + M)$，每次移動改為純整數 $O(1)$ 陣列查表 |
| 程式碼品質 | 包含未使用的 `<cmath>`、註解或未刪的 debug 輸出，以及先修改再回退的移動寫法 | 移除多餘標頭檔與 debug 程式碼，以 `nextRow`/`nextCol` 先檢後移，結構簡潔明確 |

### 反思

- **根本原因：** 為了避免寫 8 個 `if-else` 而直覺選用連續三角函數來處理離散四方向，沒有意識到矩陣 Y 軸向下的座標系差異與 `double` 轉 `int` 向零截斷陷阱；此外在長流程實作中容易前後失焦，例如前面決定用 1-based 儲存迷宮，後面寫 `isRowColValid` 時卻慣性寫成 `< 0`，以及重寫時漏掉起始座標輸入與誤判 `while (caseNum--)` 的剩餘計數。
- **學到的教訓：**
  1. 凡是四方向或八方向的網格模擬題，標準做法一律是「整數方向索引＋偏移查表陣列（`dRow`、`dCol`、`dChar`）＋模運算轉向」，既不需要寫一堆 `if-else`，也完全沒有浮點誤差與座標翻轉問題。
  2. 決定採用 1-based 索引時，整個程式的合法範圍都是 `1..N`，所有邊界條件必須一致對應，不能憑習慣混入 0-based 的 `< 0`。
  3. UVa 題目要求相鄰測資以空白行分隔且結尾不空行時，搭配 `while (caseNum--)` 的固定寫法為 `if (caseNum > 0) cout << "\n";`。
- **後續行動：**
  - **建立網格模擬模板習慣：** 日後解考場迷宮或網格題，開頭直接宣告方向查表陣列並在函式或註解標明索引範圍（`1..rowNum`、`1..colNum`），移動一律採先計算 `nextRow`/`nextCol` 驗證合法後再更新座標的模式。
  - **提交前逐項檢查輸入輸出：** 寫完主迴圈後，固定核對每一段題目輸入（測資數、空白行、地圖、起始座標、指令）是否都有對應讀取，並以 2 筆測資手算追蹤 `while (caseNum--)` 結尾的空白行邏輯。

## 8. 進階優化與程式碼健檢

### 演算法與效能進階

- **漸進複雜度已達理論下界：** 本題每組測資必須完整讀入 $R \times C$ 地圖與長度 $L$ 的指令序列，而最終版每個指令皆為 $O(1)$ 查表模擬，因此時間複雜度 $O(T \cdot (R \cdot C + L))$ 與空間複雜度 $O(R \cdot C)$ 已達理論最優，無須為此硬湊其他演算法。
- **常數因子與記憶體佈局優化：**
  1. **以 `vector<string>` 取代 `vector<vector<char>>`：** 目前第 30 到 39 行先配置二維 `vector`，再用雙層迴圈逐字元複製 `line.at(col - 1)`。改用 `vector<string> maze(rowNum + 1)` 直接以 `getline(cin, maze[row])` 讀入整列（搭配 0-based 欄索引，或在列首補一個哨兵字元保留 1-based），可省去內層複製迴圈與多餘的 heap 配置，並改善快取區域性。
  2. **哨兵邊界技巧（Sentinel Padding）：** 在迷宮四周外圍多包一圈牆壁 `'*'`（尺寸 `(rowNum + 2) x (colNum + 2)`），機器人嘗試走出邊界時會直接撞到外圍的 `'*'`，連 `isRowColValid` 邊界檢查函式都可以省略，將「越界檢查」與「撞牆檢查」合併為單一條件。
  3. **簡化跨行指令讀取：** 由於指令皆為單一非空白字元（`'R'`、`'L'`、`'F'`、`'Q'`）且題目保證每組測資必以 `'Q'` 結尾，改用 `char cmd; while (cin >> cmd && cmd != 'Q')` 可讓輸入串流自動跳過所有空白與換行，省去外層 `while (getline)`、內層 `for` 迴圈與 `isQuit` 旗標。
  4. **`[]` 與 `.at()` 的取捨：** 在已透過 `isRowColValid` 或哨兵邊界確保不越界的前提下，改用 `maze[nextRow][nextCol]` 可省去 `.at()` 每次存取的邊界檢查分支開銷。
- **延伸學習關鍵字：** Cache Locality（快取區域性）、Sentinel Value（哨兵值／邊界填充）、Deterministic Finite Automaton / State Machine（有限狀態機模擬）。

### 程式碼品質與 C++ 慣用法

- **命名品味與常數修飾：**
  - `dChar`、`dRow`、`dCol` 與 `dIndex` 的前綴 `d` 較簡略，容易混淆是 delta 還是 direction；建議將唯讀查表陣列加上 `constexpr` 並移至 `while (caseNum--)` 迴圈外避免每筆測資重複初始化，命名為 `kDirChar`、`kDirRow`、`kDirCol`（或 `DIR_CHAR`、`DR`、`DC`），狀態變數改為 `dir`。
  - `isRowColValid` 略顯冗長，改為 `inBounds(row, col, rowNum, colNum)` 更貼近 C++ 網格題慣例。
- **控制流程精簡與型別安全：**
  - 第 9 到 13 行 `isRowColValid` 內的多層 `if / else if` 可直接精簡為單行布林運算式。
  - 第 74 行 `isRowColValid(...) == true` 與第 81 行 `isQuit == true` 屬冗餘布林比較，應直接寫 `isRowColValid(...)` 與 `isQuit`。
  - 第 54 行 `for (int i = 0; i < line.size(); i++)` 混用了有號 `int` 與無號 `size_t`（編譯器開啟 `-Wsign-compare` 會發出警告），改用 range-based for（`for (char cmd : line)`）或前述 `while (cin >> cmd && cmd != 'Q')` 即可徹底消除。
  - 第 42 行 `nextRow`、`nextCol` 只在 `'F'` 分支中使用，卻宣告在指令迴圈外，應縮小變數作用域至實際使用處。
  - 第 56 到 79 行針對單一字元分派邏輯，改用 `switch (cmd)` 比連續 `else if` 更清晰，且避免重複呼叫 `line.at(i)`。
- **可維護性與職責切分：** 目前所有輸入讀取、地圖建構與機器人模擬都集中在 `main()`，實務上可抽成 `solveCase()` 函式，或將機器人狀態封裝為 `struct Robot { int row, col, dir; };`，讓主程式流程一目了然。

局部改寫對照（指令迴圈與常數查表）：

```cpp
// 改寫前（片段）
char dChar[4] = {'N', 'E', 'S', 'W'};
int dRow[4] = {-1, 0, 1, 0};
int dCol[4] = {0, 1, 0, -1};
int dIndex = 0;
while (getline(cin, line)) {
    bool isQuit = false;
    for (int i = 0; i < line.size(); i++) {
        if (line.at(i) == 'Q') { isQuit = true; break; }
        else if (line.at(i) == 'R') { dIndex = (dIndex + 1) % 4; }
        else if (line.at(i) == 'L') { dIndex = (dIndex + 3) % 4; }
        else if (line.at(i) == 'F') {
            nextRow = rowPos + dRow[dIndex];
            nextCol = colPos + dCol[dIndex];
            if (isRowColValid(rowNum, colNum, nextRow, nextCol) == true && maze.at(nextRow).at(nextCol) != '*') {
                rowPos = nextRow; colPos = nextCol;
            }
        }
    }
    if (isQuit == true) break;
}
```

```cpp
// 改寫後（搭配 constexpr 查表、cin >> cmd 與 switch）
constexpr char kDirChar[4] = {'N', 'E', 'S', 'W'};
constexpr int kDirRow[4] = {-1, 0, 1, 0};
constexpr int kDirCol[4] = {0, 1, 0, -1};

char cmd;
while (cin >> cmd && cmd != 'Q') {
    switch (cmd) {
        case 'R': dir = (dir + 1) % 4; break;
        case 'L': dir = (dir + 3) % 4; break;
        case 'F': {
            int nextRow = rowPos + kDirRow[dir];
            int nextCol = colPos + kDirCol[dir];
            if (inBounds(nextRow, nextCol, rowNum, colNum) && maze[nextRow][nextCol] != '*') {
                rowPos = nextRow;
                colPos = nextCol;
            }
            break;
        }
        default: break;
    }
}
```

### 規模放大與延伸思考

- **情境一：迷宮尺寸擴大至 $10^9 \times 10^9$ 但牆壁稀疏（例如僅 $K \le 10^5$ 個牆壁）**
  - **瓶頸：** 無法開出 $R \times C$ 的二維陣列（記憶體直接爆表）。
  - **改進方向：** 改用 `unordered_set` 儲存牆壁座標以 $O(1)$ 判斷單步是否撞牆；若單次前進步數也可能高達 $10^9$（例如指令改為 `F 1000000`），則將同一列與同一行的牆壁座標分別排序存入 `vector` 或 `set`，移動時以二分搜尋（`std::lower_bound` / `std::upper_bound`）在 $O(\log K)$ 時間內直接定位最近一面牆。
- **情境二：地圖維持 $60 \times 60$，但指令序列重複執行 $10^{12}$ 次**
  - **瓶頸：** 逐指令模擬會 Time Limit Exceeded。
  - **改進方向：** 機器人的狀態 `(row, col, dir)` 總數至多只有 $4 \cdot R \cdot C \le 14,400$ 種。依鴿籠原理，反覆執行同一段指令必定在 $4 \cdot R \cdot C$ 輪內進入循環，可用雜湊表記錄首次造訪時間求循環節（Cycle Detection），或預先建立每個狀態走完一整輪後的轉移表，再以倍增法（Binary Lifting）在 $O(R \cdot C \log K)$ 時間內直接跳躍 $K$ 輪。
- **延伸學習關鍵字：** Binary Search on Sorted Coordinates（座標二分搜尋）、Coordinate Compression（座標壓縮）、Cycle Detection（鴿籠原理與判圈法）、Binary Lifting（倍增法）。

## 9. AI 使用聲明

- AI 工具僅用於輔助學習，例如透過提問引導排查錯誤、釐清觀念與整理報告內容。
- 本人已獨立理解問題原因、完成程式碼修改、通過線上評測驗證，並審閱確認本報告的反思內容。

### AI 使用紀錄

| 題號／題目名稱 | 使用的 AI 工具 | 使用方式 | 獨立完成的驗證 |
|---|---|---|---|
| UVa 10377 / Maze Traversal | Antigravity（搭配 [janestreet/agent_skills: Agent skills](https://github.com/janestreet/agent_skills) 的 `socratic-tutor` 技能） | 在除錯對話中以 4 題診斷與蘇格拉底式提問，引導排查三角函數座標系翻轉、`double` 轉 `int` 向零截斷、僅於 `F` 更新方向、漏讀起始座標、`while (caseNum--)` 搭配 `if (caseNum > 1)` 造成 Presentation Error，以及 1-based 邊界檢查誤寫 `< 0` 等問題，並引導推導 `(dir + 1) % 4`、`(dir + 3) % 4` 與 `dRow`/`dCol`/`dChar` 查表寫法 | 自行重寫並完成 `10377_v2.cpp`、提交線上評測（VJudge / UVa）確認獲得 Accepted，並於通過後獨立補齊 1-based 下界修正、移除未使用的 `#include <cmath>` 與 debug 註解，以及改寫為 `nextRow`/`nextCol` 試算模式 |
| UVa 10377 / Maze Traversal | Antigravity | 協助依 `README_template.md` 與 `write-report` 技能規範整理本份繁體中文檢討報告，並補充第 8 節進階優化與程式碼健檢內容 | 透過訪談確認報告粒度、提交結果、測試證據方式與程式碼健檢面向，審閱並核准實作計畫，確認各階段程式碼、反思與改進建議皆與實際程式一致 |

## 10. 最終複查清單

提交前請逐項確認：

- [x] 題目資訊、原始碼連結與提交結果皆正確無誤。
- [ ] 題目描述與反思皆以自己的話撰寫。
- [x] 解題策略、虛擬碼與複雜度分析與最終程式碼一致。
- [x] 失敗程式碼說明已指出可重現的失敗案例或清楚交代不完整之處。
- [x] 測試表格已包含一般案例、邊界案例與極端案例的佐證內容。
- [x] AI 使用紀錄完整且準確。
