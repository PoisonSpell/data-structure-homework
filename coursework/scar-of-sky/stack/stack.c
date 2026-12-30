#include "stack.h"

/* 栈与递归。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 06 客栈十二级。用递归求解：走完 n 级 = 先走 1 级 + 先走 2 级。 */
int stair_ways(int n) {
    if (n <= 1) {
        return 1;                   /* 0 级算 1 种走法 */
    }
    return stair_ways(n - 1) + stair_ways(n - 2);
}

/* 07 山路四十级。另写一个非递归版本，保留上面的解法。 */
int stair_ways_fast(int n) {
    int prev = 1;                   /* 0 级：1 种 */
    int cur = 1;                    /* 1 级：1 种 */
    for (int i = 2; i <= n; ++i) {
        int next = prev + cur;
        prev = cur;
        cur = next;
    }
    return cur;                     /* n = 0 时循环不执行，恰好返回 1 */
}

/* 11 未了的心愿。先完成当前任务，再接取一组新嘱托。 */
int update_tasks(TaskStack *s, int done, const int next[], int n) {
    (void)s; (void)done; (void)next; (void)n;
    return -2;                      /* 未选做 */
}
