#include "sort.h"
#include <stdlib.h>

/* 排序与稳定分组。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 08 听天由命。Fisher–Yates：从右向左，每轮在剩余区间里取一个随机下标交换。
   种子由调用方 srand()，函数内不调用 srand()。 */
void shuffle(int arr[], int n) {
    if (arr == NULL || n < 2) {
        return;                     /* 剩余不足两个，不再取随机数 */
    }
    for (int i = n - 1; i > 0; --i) {
        int j = rand() % (i + 1);   /* 0..i 之间选签，允许选中末尾自己 */
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

/* 13 谁在前面 */
int draw_order(const int y[], int n, int order[]) {
    (void)y; (void)n; (void)order;
    return -2;                      /* 未选做 */
}
