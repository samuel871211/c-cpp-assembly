## Windows 安裝 C 開發環境

- 從 Microsoft Store 安裝 Windows Subsystem for Linux
- 從 Microsoft Store 安裝 Ubuntu
- 進入 Ubuntu 後 `sudo apt update && sudo apt install -y build-essential gdb`
- VSCode 打開此專案，在 VSCode 的終端機輸入 wsl
- 編譯 `gcc -O0 -g -Wall -Wextra unit1/ex01_memory_layout.c -o unit1/ex01`
  - `gcc`：GNU C Compiler，把 C 原始碼編譯成 Linux 執行檔（ELF）
  - `-O0`：關閉最佳化。學記憶體與漏洞時必加；否則編譯器可能會把「看起來沒用到」的變數直接最佳化掉，或放進 register 而不放進 stack
  - `-g`：在執行檔中保留 debug symbols（變數名、C 程式碼行號），之後用 GDB 除錯時才看得到對應的 C 程式碼
  `-Wall -Wextra`：開啟幾乎所有編譯器警告（Warnings），幫你提早抓出型別不合、未初始化等 C 常見地雷
  `unit1_ex01_memory_layout.c`：要編譯的來源檔案
  `-o unit1_ex01`：指定輸出的執行檔名稱（-o = output）。不寫的話，gcc 預設會產出叫 a.out 的檔案
- 執行 `./unit1/ex01`

## 名詞解釋

- ELF（Executable and Linkable Format） 是 Linux 系統標準的二進位檔案格式，用來存放執行檔、目的檔（.o）與共享函式庫（.so）
- register（暫存器）：位在 CPU 內部，速度極快，但數量很少，而且沒有記憶體位址
- stack（堆疊）：位在主記憶體（RAM）裡，每個位置都有記憶體位址（例如 0x7ffd...）
- .text（Text Segment）：存放編譯後的機器碼（machine code），也就是函式指令（例如 main()）。它的權限通常是「可讀、可執行、不可寫」，用來防止程式執行時意外覆寫自己的指令
.data（Data Segment）：存放有初始值（且不為 0）的 global 變數與 static 變數。這些初始值會直接儲存在執行檔裡，權限為「可讀、可寫」
.bss（Block Started by Symbol）：存放沒有初始值（或初始值為 0）的 global 變數與 static 變數。為了節省執行檔大小，硬碟裡不會存一堆 0，而是在程式啟動時由作業系統自動將這塊區域清成 0，權限同樣為「可讀、可寫」
- 以上三者可以用 `size unit1_ex01` 印出查看
  ```
  text    data     bss     dec     hex filename
  2240     628      12    2880     b40 unit1_ex01
  ```
- 二補數（Two's Complement）就是現代電腦用來表示「負整數」的標準二進位編碼規則
- 要算出某個正數的負數版本，只要記住兩步口訣：「0 和 1 全部反轉，再加 1」
  - 以 4-bit 的 `5` 變成 `-5` 為例
  - `+5` 的二進位：`0101`
  - 全部反轉（0 變 1、1 變 0）：`1010`
  - 再加 1：`1011`（這就是 -5，當成無號數讀就是 2^4 - 5）
- Memory Alignment（記憶體對齊）與 Padding：為了效能，CPU 規定 struct 內每個欄位必須放在「自己大小」的倍數位址上（例如 8 bytes 的 `uint64_t` 必須放在 8 的倍數開頭），不足的空間會自動補空白（padding）。
  - `BadLayout`（1 + 8 + 1）：`a` 放 offset `0`（1 byte）；`b` 必須放在 8 的倍數，因此在 `1～7` 補 7 bytes padding，`b` 放 `8～15`；`c` 放 `16`，最後為了湊滿 8 的倍數再補 7 bytes padding → 總共 24 bytes。
  - `GoodLayout`（8 + 1 + 1）：`b` 放 `0～7`、`a` 放 `8`、`c` 放 `9`，最後補 6 bytes padding → 總共 16 bytes。