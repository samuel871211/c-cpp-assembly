#include <stdio.h>

// === 實驗 A：多參數函式（觀察 System V AMD64 ABI 暫存器傳參）===
// 寫一個函式 int sum6(int a, int b, int c, int d, int e, int f)
// 回傳 a + b + c + d + e + f
// 再寫一個函式 int sum8(int a, int b, int c, int d, int e, int f, int g, int h)
// 回傳 8 個參數的總和（觀察第 7、8 個參數如何透過 stack 傳遞）

// objdump -d -M intel ex05
// 前六個參數會被放到 CPU 的 Register (暫存器)
// RDI、RSI、RDX、RCX、R8、R9
// 第七個參數以後會放到 stack
int sum6(int a, int b, int c, int d, int e, int f) {
    return a + b + c + d + e + f;
}
int sum8(int a, int b, int c, int d, int e, int f, int g, int h) {
    return a + b + c + d + e + f + g + h;
}


// === 實驗 B：遞迴函式（觀察 Stack Frame 與 return address）===
// TODO (B): 寫一個遞迴函式 int factorial(int n)
// 當 n <= 1 時回傳 1，否則回傳 n * factorial(n - 1)
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}


int main(void) {
    // 呼叫 sum6(1, 2, 3, 4, 5, 6) 並印出結果
    // 呼叫 sum8(1, 2, 3, 4, 5, 6, 7, 8) 並印出結果
    // 呼叫 factorial(5) 並印出結果
    int r6 = sum6(1,2,3,4,5,6);
    printf("sum6: %d\n", r6);
    int r8 = sum8(1,2,3,4,5,6,7,8);
    printf("sum8: %d\n", r8);
    int r5 = factorial(5);
    printf("factorial: %d\n", r5);


    return 0;
}
