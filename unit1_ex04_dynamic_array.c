#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // === 實驗 A：用 malloc 配置初始容量為 2 的 int 陣列 ===
    // TODO (A): 宣告 size_t cap = 2;
    //           用 malloc(cap * sizeof(int)) 配置 int *arr
    //           檢查 arr == NULL 的錯誤處理，並填入 arr[0] = 10; arr[1] = 20;
    size_t cap = 2;
    int *arr = malloc(cap * sizeof(int));
    if (arr == NULL) {
        puts("malloc failed");
        return 1;
    }
    arr[0] = 10;
    arr[1] = 20;
    printf("arr[0]: %d\n", arr[0]);
    printf("arr[1]: %d\n", arr[1]);

    // === 實驗 B：用 realloc 擴充容量到 4 ===
    // TODO (B): 將 cap 改成 4，用 realloc(arr, cap * sizeof(int)) 擴充
    //           填入 arr[2] = 30; arr[3] = 40;
    //           用 for 迴圈印出 arr[0] ~ arr[3]

    // === 實驗 C：刻意測試 Out-of-Bounds ===
    // TODO (C): 試著印出 arr[10] 的值（超出合法範圍 0~3），觀察 C 不會報 IndexError

    // === 實驗 D：釋放記憶體並清空指標 ===
    // TODO (D): free(arr); 並將 arr = NULL;

    return 0;
}
