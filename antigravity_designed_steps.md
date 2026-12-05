# C 語言、Assembly 與 Binary Exploitation 學習課綱

## 環境與教學規則（給新對話的 AI 備忘）
- **背景**：具 TypeScript / Node.js 與 Web Security (CVE) 經驗，跳過基礎語法，聚焦底層記憶體與漏洞成因。
- **開發環境**：Windows VS Code 編輯 + WSL2 Ubuntu (`gcc -O0 -g -Wall -Wextra` 編譯執行)。
- **教學節奏**：每次只推進 1～2 個小步驟；先出實作規格由使用者手寫，跑完看輸出後再解釋底層原因。

學習模式：**先手寫 20～50 行 C → `gcc -O0 -g -Wall -Wextra` 編譯觀察 → GDB / pwndbg 看記憶體真相 → 刻意觸發漏洞**。

---

## Unit 1：C 的記憶體與型別地雷（1～2 週，純手寫 C）
目標：建立「變數 = 一段記憶體 bytes」的直覺。

- [x] **練習 1（Memory Layout）**：印出 `text`、`data`、`bss`、`heap`、`stack` 位址，確認 stack 成長方向與 heap chunk 間距。
- [ ] **練習 2（Integer Bugs）**：寫出 signed/unsigned 比較陷阱與 Integer Overflow（模擬 `malloc(len + 1)` 溢位）。
- [ ] **練習 3（Pointer 與 String）**：不用標準函式庫，手寫簡易版 `my_strlen`、`my_strcpy`，並實驗 `struct` memory alignment 與 function pointer。
- [ ] **練習 4（手動管理記憶體）**：用 `malloc`/`realloc`/`free` 手寫簡易動態陣列，刻意製造並觀察 Out-of-Bounds 與 Memory Leak。

---

## Unit 2：Assembly 對照與 GDB 除錯（1～2 週，手寫 C + GDB）
目標：能看懂自己寫的 C 程式編譯後的 x86-64 assembly，並用 GDB 檢查記憶體。

- [ ] **練習 5（Calling Convention）**：手寫多參數函式與遞迴，用 `objdump` 對照 C 與 x86-64 assembly，觀察參數如何放進 `rdi`、`rsi`、`rdx`。
- [ ] **練習 6（GDB + pwndbg 實戰）**：設中斷點單步執行，觀察 `call` / `ret` 如何改變 `rsp`、`rbp`、`rip`。

---

## Unit 3：Stack 漏洞與防護機制（2 週，手寫漏洞 + 寫 Exploit）
目標：理解 Stack 記憶體如何被破壞與劫持控制流。

- [ ] **練習 7（Stack Buffer Overflow）**：手寫有溢位漏洞的 C 程式（先關閉 Canary/PIE），用 Python 寫 exploit 覆寫 return address 跳到指定函式。
- [ ] **練習 8（Format String）**：手寫 `printf(user_input)` 漏洞，練習洩漏 stack 記憶體內容。
- [ ] **練習 9（開啟防護）**：逐一打開 Stack Canary、NX、ASLR/PIE，觀察原本的 exploit 為什麼失效。

---

## Unit 4：Heap 機制與 Use-After-Free（2～3 週，手寫 C + pwndbg）
目標：搞懂 glibc `ptmalloc2` 與 UAF 成因。

- [ ] **練習 10（UAF 與 Double Free）**：手寫物件配置與釋放流程，用 `pwndbg` 的 `vis_heap_chunks` 與 `bins` 觀察 `tcache` chunk 的重用與 metadata。
- [ ] **練習 11（小型實戰專案）**：手寫一個簡易 CLI 物件管理器（新增 / 刪除 / 顯示 / 執行），自己埋入 UAF 再親手利用它劫持 function pointer。

---

## 推薦線上課程與練習資源

### C 語言與底層系統
- **Beej's Guide to C Programming**：簡潔白話，適合快速查 C 語法與 pointer 觀念。
- **Harvard CS50x（Week 4 Memory / Week 5 Data Structures）**：手寫 C 作業品質極高。
- **CMU 15-213 / CS:APP（Bomb Lab / Attack Lab）**：看 Assembly 拆炸彈與手寫 Buffer Overflow / ROP payload 的經典實作。

### Binary Exploitation 實戰平台
- **pwn.college**：系統化免費平台，從 Assembly、GDB、Memory Errors 一路帶到 Heap Exploitation。
- **pwnable.kr**：經典入門題庫，推薦先刷 *Toddler's Bottle* 系列。
- **shellphish/how2heap**：極簡 C 程式碼示範各種 glibc heap 漏洞（含 UAF），適合用 GDB 一步步追蹤。
