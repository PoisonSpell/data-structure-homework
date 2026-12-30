#include "linked_list.h"
#include <stdlib.h>
#include <limits.h>

/* 链表。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 01 封面选章，建立双向循环链表 */
int init_cover(ChapterMenu *menu, const int order[], int n) {
    if (menu == NULL || n < 0 || n > CHAPTERS || (n > 0 && order == NULL)) {
        return -1;
    }
    if (n == 0) {
        /* 空菜单：没有选中项 */
        menu->current = NULL;
        return -1;
    }

    /* 按 order 给出的左右顺序把 nodes 串成双向循环链表，
       编号 i 使用 nodes[i]，所以 node->id 直接取 order[i] */
    for (int i = 0; i < n; ++i) {
        Chapter *node = &menu->nodes[order[i]];
        node->id = order[i];
        node->prev = &menu->nodes[order[(i + n - 1) % n]];
        node->next = &menu->nodes[order[(i + 1) % n]];
    }

    /* 默认选中第一章 */
    menu->current = &menu->nodes[order[0]];
    return order[0];
}

/* 01 封面选章，响应左右方向键 */
int move_cover(ChapterMenu *menu, RingOp direction) {
    if (menu == NULL || menu->current == NULL) {
        return -1;
    }
    /* 环上左右各走一步，只改 current */
    menu->current = (direction == LEFT) ? menu->current->prev : menu->current->next;
    return menu->current->id;
}

/* 02 初得宝物。本题未选做（题目 1~3 只要求任选一道，本仓库选的是第 01 题）。 */
int bag_add(BagNode *head, int itemId, int quantity) {
    (void)head; (void)itemId; (void)quantity;
    return -2;
}

/* 03 行囊用药。消耗指定数量，用完时删除并释放结点。 */
int bag_consume(BagNode *head, int itemId, int quantity) {
    (void)head; (void)itemId; (void)quantity;
    return -2;   /* 未选做 */
}

/* 10 保存游戏进度。复制人物状态和整条行囊链表，失败时保留原存档。 */
int save_game(SaveSlot *slot, const GameState *current) {
    (void)slot; (void)current;
    return -2;                      /* 未选做 */
}

/* 14 并肩作战 */
int merge_cues(Cue pool[], int action, int sound) {
    (void)pool; (void)action; (void)sound;
    return -2;                      /* 未选做 */
}
