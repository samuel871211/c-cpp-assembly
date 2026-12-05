#include <stdio.h>
#include <stdlib.h>

// TODO (2): 宣告一個有初始值的 global 變數 (data)
int g_init = 10;
// TODO (3): 宣告一個沒有初始值的 global 變數 (bss)
int g_uninit;

// TODO (5): 寫一個子函式 foo()，在裡面宣告一個 local 變數並印出它的位址
void foo(void) {
    int local_foo = 2;
    printf("[stack] local_foo  : %p\n", (void *)&local_foo);
}

int main(void) {
    // 1. text：印出 main 函式本身的位址
    printf("[text] main(): %p\n", (void *)main);

    // TODO (2): 印出 data global 變數的位址
    printf("[data] g_init: %p\n", (void *)&g_init);
    // TODO (3): 印出 bss global 變數的位址
    printf("[bss] g_uninit: %p\n", (void *)&g_uninit);
    // TODO (4): 用 malloc(32) 配置兩塊記憶體 a, b，印出位址與位址差
    void *a = malloc(32);
    void *b = malloc(32);
    printf("[heap] a: %p\n", a);
    printf("[heap] b: %p\n", b);
    printf("[heap] b - a = %td bytes\n", (char *)b - (char *)a);
    // TODO (5): 宣告一個 main 的 local 變數並印出位址，接著呼叫 foo()
    int local_main = 1;
    printf("[stack] local_main: %p\n", (void *)&local_main);
    foo();
    // TODO (6): 用 free() 釋放 a 與 b
    free(a);
    free(b);

    return 0;
}
