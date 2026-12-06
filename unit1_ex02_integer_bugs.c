#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int main(void) {
    // === 實驗 A：Unsigned Integer Overflow ===
    // (A1): 宣告 uint16_t len = 65535;
    uint16_t len = 65535;
    // (A2): 計算 uint16_t alloc_size = len + 1;
    uint16_t alloc_size = len + 1;
    // (A3): 用 %u 印出 len 與 alloc_size
    printf("alloc_size (should be 65536): %u\n", alloc_size); // 0

    // === 實驗 B：Signed / Unsigned 比較陷阱 ===
    // (B1): 宣告 int user_len = -5; 與 size_t max_len = 100;
    int user_len = -5;
    size_t max_len = 100;
    // (B2): 寫一個 if (user_len < max_len) 判斷，印出 "PASS" 或 "BLOCKED"
    if (user_len < max_len) {
      printf("PASS\n");
    } else {
      printf("BLOCKED\n");
    };
    // (B3): 用 %zu 印出 (size_t)user_len 的實際數值
    printf("user_len: %zu\n", (size_t)user_len); // 18446744073709551611 (2^64 - 5)

    return 0;
}
