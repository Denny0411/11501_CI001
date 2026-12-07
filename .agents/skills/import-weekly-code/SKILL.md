---
name: import-weekly-code
description: >-
  Import weekly on-class C++ source files for the 11501_CI001 course repository
  from a USB drive or specified source folder into
  On-Site_Examinations/Week<N>_<0M>_UVa<ID>/ with _onClass naming conventions,
  verify file integrity using SHA256 hashes, and optionally commit on the
  current branch or git worktree. Use when the user asks to copy, organize, or
  import weekly C++ exam files into On-Site_Examinations.
---

# 每週課堂程式碼匯入與建檔流程

本技能規範在 `11501_CI001` 課程專案中，將每週課堂撰寫的 C++ 原始碼自隨身碟或指定來源目錄匯入 `On-Site_Examinations/`，依既有命名慣例建檔、驗證完整性，並在確認後於目前分支建立提交的標準流程。

## 步驟 1：確認工作區、Git 狀態與來源目錄

1. 確認目前工作區是主專案目錄還是 git worktree，並檢查目前所在分支與 `git status`。若對話位於 worktree 中，所有新增資料夾與複製目標皆以該 worktree 底下的 `On-Site_Examinations/` 為準，不可誤寫回主目錄的 `main` 分支。
2. 確認來源目錄檔案清單：若使用者未另行指定來源路徑，預設檢查 `E:\CI001 C++實習（一）\week<N>`。
3. 留意執行權限邊界：若來源路徑位於外部磁碟（如 `E:\`），或工作區位於 worktree 而 `.git` 指向主目錄外部路徑，先於沙盒內嘗試，遭權限阻擋時再僅針對該筆存取或 git 指令請求於沙盒外執行。

## 步驟 2：套用資料夾與檔名慣例並向使用者確認

1. 題目資料夾格式：`On-Site_Examinations/Week<N>_<0M>_UVa<ID>`。
   - `<N>` 為週次數字，不補零（例如 `Week13`）。
   - `<0M>` 為兩位數課堂題號，個位數補零（例如 `01`、`07`），保留課堂原始題號，即使中間有跳號亦不重編。
   - `<ID>` 為 UVa 題號（例如 `11586`）。
2. 課堂原始碼檔名：所有自課堂匯入的 `.cpp` 皆於副檔名前加上 `_onClass` 後綴（例如 `1_12250.cpp` -> `1_12250_onClass.cpp`）。
3. 單題多版本處理：若同一題有多份課堂版本（例如 `3_11586.cpp` 與 `3_11586_v2.cpp`），全部保留並皆加上 `_onClass` 後綴（`3_11586_onClass.cpp`、`3_11586_v2_onClass.cpp`），放入同一題目資料夾。
4. 執行複製前，先列出「來源檔案 -> 目標路徑」對照表讓使用者確認；若有無法從檔名直接判斷週次、題號或 UVa ID 的檔案，先詢問確認再處理。

## 步驟 3：建立目錄並複製檔案

1. 於目標工作區的 `On-Site_Examinations/` 建立缺少的 `Week<N>_<0M>_UVa<ID>` 資料夾。
2. 複製所有確認後的 `.cpp` 檔案至對應目標路徑。若目標檔案已存在，先向使用者確認是否覆蓋，避免誤蓋既有檔案。

## 步驟 4：SHA256 雜湊完整性驗證

複製完成後，計算來源目錄與目標目錄所有已複製檔案的 SHA256 雜湊值並逐一比對（例如使用 `Get-FileHash -Algorithm SHA256`），確認每一份目標檔案皆與來源檔案完全一致。

## 步驟 5：確認後於目前分支建立 Commit

1. 驗證通過後，先顯示 `git status` 與預計納入提交的檔案清單，向使用者確認是否於目前所在分支建立 commit。
2. 取得確認後，執行 `git add`（僅針對本次新增的題目資料夾）與 `git commit`，提交訊息遵循專案慣例：`Add Week<N> on-class solutions for UVa <ID1>, <ID2>, ...`。
3. 絕不自動合併回 `main` 或執行 `git push`，將合併與推送留待使用者完成課後修正與筆記後再決定。
