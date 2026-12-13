#include <stdio.h>

// 編譯指令：
// gcc -O0 -g -Wall -Wextra unit2_ex06_gdb_stack_frame.c -o ex06
//
// GDB 觀察指令：
// gdb ./ex06
// (gdb) break main
// (gdb) run
// (gdb) info registers rsp rbp rip
// (gdb) si   # 單步執行組語指令，觀察 call / ret 如何改變 rsp、rbp、rip

// === 實驗 A：雙層函式呼叫（觀察 Stack Frame 建立與銷毀）===

// TODO (A): 寫一個函式 int helper(int x)
//           宣告一個區域變數 int local_h = x * 2;
//           回傳 local_h + 1


// TODO (B): 寫一個函式 int compute(int a, int b)
//           宣告一個區域變數 int sum = a + b;
//           呼叫 helper(sum) 並將結果加上 10 後回傳


int main(void) {
    // TODO (C): 宣告 int result = compute(3, 4);
    //           使用 printf 印出 "result: %d\n", result


    return 0;
}
