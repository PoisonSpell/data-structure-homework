#include "queue.h"
#include <math.h>
#include <stddef.h>

/* 队列。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 05 如影随形。rear 指向下一次写入的位置，容量固定，用取模实现回绕。 */
int enqueue(TrailQueue *q, Position pos) {
    if (q == NULL || q->size >= CAPACITY) {
        return 0;                   /* 队满不覆盖旧数据 */
    }
    q->data[q->rear] = pos;
    q->rear = (q->rear + 1) % CAPACITY;
    q->size++;
    return 1;
}

int dequeue(TrailQueue *q, Position *pos) {
    if (q == NULL || pos == NULL || q->size == 0) {
        return 0;                   /* 队空时输出保持不变 */
    }
    *pos = q->data[q->front];
    q->front = (q->front + 1) % CAPACITY;
    q->size--;
    return 1;
}
