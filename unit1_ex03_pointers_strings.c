#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

// === 實驗 A：手寫 my_strlen ===
// (A): 實作 my_strlen，計算以 '\0' 結尾的字串長度（不可呼叫 strlen）
size_t my_strlen(const char *s) {
    size_t len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

// === 實驗 B：Struct Memory Alignment ===
typedef struct {
    char a;      // 1 byte
    uint64_t b;  // 8 bytes
    char c;      // 1 byte
} BadLayout;

typedef struct {
    uint64_t b;  // 8 bytes
    char a;      // 1 byte
    char c;      // 1 byte
} GoodLayout;

// === 實驗 C：Function Pointer ===
void normal_fn(void) {
    puts("[C] normal_fn() called.");
}

void hacked_fn(void) {
    puts("[C] hacked_fn() called!");
}

int main(void) {
    // 實驗 A：測試 my_strlen("hello, c") 並用 %zu 印出結果
    const char *msg = "hello, c";
    printf("[A] my_strlen(\"%s\") = %zu\n", msg, my_strlen(msg));

    // (B): 用 sizeof() 印出 BadLayout 與 GoodLayout 的大小，觀察兩者差異
    BadLayout badLayout = {
        .a = '0',
        .b = 123,
        .c = '1'
    };
    GoodLayout goodLayout = {
        .a = '0',
        .b = 123,
        .c = '1'
    };
    printf("sizeof badLayout = %zu\n", sizeof(badLayout)); // 24
    printf("sizeof goodLayout = %zu\n", sizeof(goodLayout)); // 16

    // (C): 宣告一個 function pointer: void (*action)(void)
    //           先指向 normal_fn 並呼叫 action()，再改指向 hacked_fn 並呼叫 action()
    void (*action)(void) = normal_fn;
    action(); // [C] normal_fn() called.

    action = hacked_fn;
    action(); // [C] hacked_fn() called!

    return 0;
}
