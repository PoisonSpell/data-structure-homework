/*
 * 数据结构课程设计 1：简易音乐播放器
 * ------------------------------------------------------------
 * 数据结构：
 *   歌曲库   —— 单链表（ListNode），支持尾插、查找、删除、修改、排序、随机取歌
 *   播放队列 —— 链式队列（Queue，front / rear / size），支持入队、出队、打乱、清空
 *   播放历史 —— 两个队列模拟的栈（Stack：in + tmp），支持入栈、出栈、取栈顶、清空
 *
 * 编译：gcc -Wall -Wextra music_player.c -o music_player
 * 运行：./music_player
 * 说明：Windows 控制台若为 GBK，编译时追加 -fexec-charset=GBK
 * ------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN    64   /* 歌名缓冲区长度（含 '\0'） */
#define MAX_SINGER_LEN  64   /* 歌手缓冲区长度（含 '\0'） */
#define MAX_ALBUM_LEN   64   /* 专辑缓冲区长度（含 '\0'） */
#define MAX_HISTORY     50   /* 播放历史最多保留的条数 */

/* ============================ 歌曲与数据结构 ============================ */

typedef struct {
    char name[MAX_NAME_LEN];
    char singer[MAX_SINGER_LEN];
    char album[MAX_ALBUM_LEN];
} Song;

/* 歌曲库节点：单链表 */
typedef struct ListNode {
    Song song;
    struct ListNode *next;
} ListNode;

/* 播放队列节点：链式队列 */
typedef struct QueueNode {
    Song song;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int size;
} Queue;

/* 播放历史：用两个队列模拟一个栈，数据始终存放在 in 中 */
typedef struct {
    Queue in;    /* 数据队列，队尾即栈顶 */
    Queue tmp;   /* 中转队列，pop / peek 时临时存放 */
    int size;    /* 与 in.size 保持一致 */
} Stack;

/* ============================== 显示宽度 ============================== */

/* 解码一个 UTF-8 字符，返回占用字节数，码点写入 *cp */
static int decodeUtf8(const char *s, int *cp)
{
    const unsigned char *p = (const unsigned char *)s;
    int len;
    int value;

    if (p[0] < 0x80) {
        *cp = p[0];
        return 1;
    }
    if ((p[0] & 0xE0) == 0xC0) {
        len = 2;
        value = p[0] & 0x1F;
    } else if ((p[0] & 0xF0) == 0xE0) {
        len = 3;
        value = p[0] & 0x0F;
    } else if ((p[0] & 0xF8) == 0xF0) {
        len = 4;
        value = p[0] & 0x07;
    } else {
        *cp = p[0];
        return 1;
    }
    for (int i = 1; i < len; i++) {
        if ((p[i] & 0xC0) != 0x80) {
            *cp = p[0];
            return 1;
        }
        value = (value << 6) | (p[i] & 0x3F);
    }
    *cp = value;
    return len;
}

/* 判断码点是否为双宽字符（中日韩文字与全角符号） */
static int charWidth(int cp)
{
    if (cp >= 0x1100 &&
        (cp <= 0x115F ||
         (cp >= 0x2E80 && cp <= 0xA4CF) ||
         (cp >= 0xAC00 && cp <= 0xD7A3) ||
         (cp >= 0xF900 && cp <= 0xFAFF) ||
         (cp >= 0xFE30 && cp <= 0xFE6F) ||
         (cp >= 0xFF00 && cp <= 0xFF60) ||
         (cp >= 0xFFE0 && cp <= 0xFFE6) ||
         (cp >= 0x1F300 && cp <= 0x1F64F))) {
        return 2;
    }
    return 1;
}

/* 输出一个定宽单元格：超宽截断，不足补空格 */
static void printCell(const char *text, int width)
{
    const char *p = text != NULL ? text : "";
    int used = 0;

    while (*p != '\0') {
        int cp = 0;
        int len = decodeUtf8(p, &cp);
        int w = charWidth(cp);
        if (used + w > width) {
            break;
        }
        fwrite(p, 1, (size_t)len, stdout);
        used += w;
        p += len;
    }
    while (used < width) {
        putchar(' ');
        used++;
    }
}

/* ============================== 输入辅助 ============================== */

/* 读一行文本，去掉换行；超长时丢弃本行剩余字符，避免影响下一次读取 */
static void readLine(const char *prompt, char *buf, int size)
{
    size_t len;

    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        return;
    }
    while (getchar() != '\n' && !feof(stdin)) {
        /* 丢弃超长部分 */
    }
}

/* 读一个整数，失败返回 0（不改变 *value） */
static int readInt(const char *prompt, int *value)
{
    char line[32];
    char extra;
    int parsed;

    readLine(prompt, line, sizeof(line));
    parsed = sscanf(line, "%d %c", value, &extra);
    return parsed == 1;
}

/* 读取并校验一首歌的信息，歌名不能为空 */
static int inputSong(Song *song)
{
    readLine("歌名：", song->name, MAX_NAME_LEN);
    if (song->name[0] == '\0') {
        printf("[提示] 歌名不能为空，已取消。\n");
        return 0;
    }
    readLine("歌手：", song->singer, MAX_SINGER_LEN);
    readLine("专辑：", song->album, MAX_ALBUM_LEN);
    return 1;
}

/* ========================= 歌曲库（单链表） ========================= */

static int getListLength(const ListNode *head)
{
    int count = 0;

    for (const ListNode *cur = head; cur != NULL; cur = cur->next) {
        count++;
    }
    return count;
}

/* 创建节点：独立分配 Song，失败返回 NULL */
static ListNode *createListNode(const Song *song)
{
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));

    if (node == NULL) {
        printf("[错误] 内存不足，歌曲节点创建失败。\n");
        return NULL;
    }
    node->song = *song;
    node->next = NULL;
    return node;
}

/* 尾插法加入歌曲库 */
static int addSongToList(ListNode **head, const Song *song)
{
    ListNode *node;
    ListNode *tail;

    if (head == NULL || song == NULL) {
        return 0;
    }
    node = createListNode(song);
    if (node == NULL) {
        return 0;
    }
    if (*head == NULL) {
        *head = node;
        return 1;
    }
    tail = *head;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = node;
    return 1;
}

/* 按歌名查找，返回首个匹配节点 */
static ListNode *findSongInList(ListNode *head, const char *name)
{
    for (ListNode *cur = head; cur != NULL; cur = cur->next) {
        if (strcmp(cur->song.name, name) == 0) {
            return cur;
        }
    }
    return NULL;
}

/* 按歌名删除，删除头节点时必须通过二级指针改到调用方的 head */
static int deleteSongFromList(ListNode **head, const char *name)
{
    ListNode *prev = NULL;
    ListNode *cur;

    if (head == NULL || *head == NULL) {
        return 0;
    }
    cur = *head;
    while (cur != NULL && strcmp(cur->song.name, name) != 0) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        return 0;
    }
    if (prev == NULL) {
        *head = cur->next;
    } else {
        prev->next = cur->next;
    }
    free(cur);
    return 1;
}

/* 修改歌曲信息：直接回车表示保留原值 */
static int modifySongInList(ListNode *head, const char *name)
{
    ListNode *target = findSongInList(head, name);
    char buf[MAX_NAME_LEN];

    if (target == NULL) {
        return 0;
    }
    printf("（直接回车表示保留原值）\n");
    readLine("新歌名：", buf, MAX_NAME_LEN);
    if (buf[0] != '\0') {
        snprintf(target->song.name, MAX_NAME_LEN, "%s", buf);
    }
    readLine("新歌手：", buf, MAX_SINGER_LEN);
    if (buf[0] != '\0') {
        snprintf(target->song.singer, MAX_SINGER_LEN, "%s", buf);
    }
    readLine("新专辑：", buf, MAX_ALBUM_LEN);
    if (buf[0] != '\0') {
        snprintf(target->song.album, MAX_ALBUM_LEN, "%s", buf);
    }
    return 1;
}

/* 冒泡排序：只交换节点内的 Song 数据，链表结构不动 */
static void sortSongsByName(ListNode *head)
{
    int swapped;

    if (head == NULL) {
        return;
    }
    do {
        swapped = 0;
        for (ListNode *cur = head; cur->next != NULL; cur = cur->next) {
            if (strcmp(cur->song.name, cur->next->song.name) > 0) {
                Song tmp = cur->song;
                cur->song = cur->next->song;
                cur->next->song = tmp;
                swapped = 1;
            }
        }
    } while (swapped);
}

/* 显示整个歌曲库 */
static void displayAllSongs(const ListNode *head)
{
    int index = 1;

    if (head == NULL) {
        printf("歌曲库为空，请先添加歌曲。\n");
        return;
    }
    printf("\n歌曲库（共 %d 首）：\n", getListLength(head));
    printf("  ");
    printCell("序号", 6);
    printCell("歌名", 20);
    printCell("歌手", 16);
    printCell("专辑", 16);
    printf("\n");
    for (const ListNode *cur = head; cur != NULL; cur = cur->next) {
        printf("  %-4d  ", index);
        printCell(cur->song.name, 20);
        printCell(cur->song.singer, 16);
        printCell(cur->song.album, 16);
        printf("\n");
        index++;
    }
}

/* 随机取一首歌，成功返回 1 */
static int getRandomSong(const ListNode *head, Song *out)
{
    int len = getListLength(head);
    int target;
    const ListNode *cur = head;

    if (len == 0 || out == NULL) {
        return 0;
    }
    target = rand() % len;
    for (int i = 0; i < target; i++) {
        cur = cur->next;
    }
    *out = cur->song;
    return 1;
}

/* 释放整条链表 */
static void clearSongList(ListNode **head)
{
    ListNode *cur;

    if (head == NULL) {
        return;
    }
    cur = *head;
    while (cur != NULL) {
        ListNode *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}

/* ========================= 播放队列（链式队列） ========================= */

static void initQueue(Queue *queue)
{
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

/* 静默入队：栈内部搬运数据时使用，不打印提示 */
static int enqueueQuiet(Queue *queue, const Song *song)
{
    QueueNode *node = (QueueNode *)malloc(sizeof(QueueNode));

    if (node == NULL) {
        printf("[错误] 内存不足，入队失败。\n");
        return 0;
    }
    node->song = *song;
    node->next = NULL;
    if (queue->rear == NULL) {
        queue->front = node;
        queue->rear = node;
    } else {
        queue->rear->next = node;
        queue->rear = node;
    }
    queue->size++;
    return 1;
}

/* 静默出队：失败返回 0 */
static int dequeueQuiet(Queue *queue, Song *out)
{
    QueueNode *node;

    if (queue == NULL || queue->front == NULL) {
        return 0;
    }
    node = queue->front;
    if (out != NULL) {
        *out = node->song;
    }
    queue->front = node->next;
    if (queue->front == NULL) {
        queue->rear = NULL;   /* 删到空时队尾必须归位 */
    }
    queue->size--;
    free(node);
    return 1;
}

static int enqueue(Queue *queue, const Song *song)
{
    if (!enqueueQuiet(queue, song)) {
        return 0;
    }
    printf("《%s》已加入播放队列。\n", song->name);
    return 1;
}

/* 出队即播放：打印正在播放的歌曲 */
static int dequeue(Queue *queue, Song *out)
{
    if (!dequeueQuiet(queue, out)) {
        printf("播放队列为空，没有可以播放的歌曲。\n");
        return 0;
    }
    printf("\n♪ 正在播放：%s - %s\n", out->name, out->singer);
    return 1;
}

static void displayQueue(const Queue *queue)
{
    int index = 1;

    if (queue->size == 0) {
        printf("播放队列为空。\n");
        return;
    }
    printf("\n播放队列（共 %d 首）：\n", queue->size);
    for (const QueueNode *cur = queue->front; cur != NULL; cur = cur->next) {
        printf("  %-4d  ", index);
        printCell(cur->song.name, 24);
        printCell(cur->song.singer, 16);
        printf("\n");
        index++;
    }
}

static void clearQueue(Queue *queue)
{
    Song tmp;

    while (dequeueQuiet(queue, &tmp)) {
        /* 逐个出队并释放 */
    }
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

/* Fisher-Yates 洗牌：先全部取出，打乱后再放回 */
static void shuffleQueue(Queue *queue)
{
    Song *songs;
    Song tmp;
    int count = 0;
    int total = queue->size;

    if (total < 2) {
        printf("播放队列不足两首歌曲，无需打乱。\n");
        return;
    }
    songs = (Song *)malloc(sizeof(Song) * (size_t)total);
    if (songs == NULL) {
        printf("[错误] 内存不足，打乱失败。\n");
        return;
    }
    while (dequeueQuiet(queue, &tmp)) {
        songs[count++] = tmp;
    }
    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Song swap = songs[i];
        songs[i] = songs[j];
        songs[j] = swap;
    }
    for (int i = 0; i < count; i++) {
        enqueueQuiet(queue, &songs[i]);
    }
    free(songs);
    printf("播放队列已重新打乱。\n");
}

/* ========================= 播放历史（双队列模拟栈） ========================= */

static void initStack(Stack *stack)
{
    initQueue(&stack->in);
    initQueue(&stack->tmp);
    stack->size = 0;
}

/* 入栈：新记录直接进 in 的队尾；超过上限时丢弃最旧的一条 */
static int push(Stack *stack, const Song *song)
{
    Song dropped;

    if (stack->size >= MAX_HISTORY) {
        if (dequeueQuiet(&stack->in, &dropped)) {
            stack->size--;
            printf("[提示] 播放历史已满 %d 条，最早的《%s》被移除。\n",
                   MAX_HISTORY, dropped.name);
        }
    }
    if (!enqueueQuiet(&stack->in, song)) {
        return 0;
    }
    stack->size++;
    return 1;
}

/* 出栈：把 in 的前 n-1 个元素搬到 tmp，剩下的就是栈顶 */
static int pop(Stack *stack, Song *out)
{
    Song tmp;
    Queue swap;

    if (stack->size == 0 || stack->in.front == NULL) {
        return 0;
    }
    for (int i = 0; i < stack->size - 1; i++) {
        if (dequeueQuiet(&stack->in, &tmp)) {
            enqueueQuiet(&stack->tmp, &tmp);
        }
    }
    if (!dequeueQuiet(&stack->in, out)) {
        return 0;
    }
    stack->size--;
    swap = stack->in;          /* 中转队列换回 in，保持数据集中存放 */
    stack->in = stack->tmp;
    stack->tmp = swap;
    return 1;
}

/* 取栈顶但不删除：搬走前 n-1 个，取出栈顶后再按原顺序放回 */
static int peekStack(Stack *stack, Song *out)
{
    Song tmp;

    if (stack->size == 0 || stack->in.front == NULL) {
        return 0;
    }
    for (int i = 0; i < stack->size - 1; i++) {
        if (dequeueQuiet(&stack->in, &tmp)) {
            enqueueQuiet(&stack->tmp, &tmp);
        }
    }
    if (!dequeueQuiet(&stack->in, out)) {
        return 0;
    }
    /* 先搬回其余记录，再把栈顶补到队尾，顺序才不会翻转 */
    while (dequeueQuiet(&stack->tmp, &tmp)) {
        enqueueQuiet(&stack->in, &tmp);
    }
    enqueueQuiet(&stack->in, out);
    return 1;
}

/* 显示播放历史：最新的在最上面 */
static void displayStack(Stack *stack)
{
    Song *songs;
    Song tmp;
    int count = 0;
    int total = stack->size;

    if (total == 0) {
        printf("播放历史为空。\n");
        return;
    }
    songs = (Song *)malloc(sizeof(Song) * (size_t)total);
    if (songs == NULL) {
        printf("[错误] 内存不足，无法显示播放历史。\n");
        return;
    }
    /* 借 tmp 中转，读出后原样放回，不破坏栈内顺序 */
    while (dequeueQuiet(&stack->in, &tmp)) {
        songs[count++] = tmp;
        enqueueQuiet(&stack->tmp, &tmp);
    }
    while (dequeueQuiet(&stack->tmp, &tmp)) {
        enqueueQuiet(&stack->in, &tmp);
    }
    printf("\n播放历史（最新在最上面，共 %d 首）：\n", count);
    for (int i = count - 1; i >= 0; i--) {
        printf("  %-4d  ", count - i);
        printCell(songs[i].name, 24);
        printCell(songs[i].singer, 16);
        printf("\n");
    }
    free(songs);
}

static void clearStack(Stack *stack)
{
    clearQueue(&stack->in);
    clearQueue(&stack->tmp);
    stack->size = 0;
}

/* 播放一首歌并把记录压入播放历史 */
static void playSong(const Song *song, Stack *history)
{
    printf("\n♪ 正在播放：%s - %s（专辑：%s）\n",
           song->name, song->singer, song->album);
    push(history, song);
}

/* ============================== 菜单 ============================== */

static void songMenu(ListNode **head, Queue *queue)
{
    int choice;
    char name[MAX_NAME_LEN];

    for (;;) {
        printf("\n----- 歌曲库管理 -----\n");
        printf("1. 添加歌曲        2. 删除歌曲\n");
        printf("3. 修改歌曲        4. 按歌名查询\n");
        printf("5. 显示全部歌曲    6. 按歌名排序\n");
        printf("7. 加入播放队列    0. 返回上级\n");
        if (!readInt("请选择：", &choice)) {
            printf("[提示] 请输入数字选项。\n");
            continue;
        }
        switch (choice) {
        case 1: {
            Song song;
            if (inputSong(&song) && addSongToList(head, &song)) {
                printf("已添加《%s》。\n", song.name);
            }
            break;
        }
        case 2:
            readLine("要删除的歌名：", name, MAX_NAME_LEN);
            if (findSongInList(*head, name) == NULL) {
                printf("歌曲库中没有《%s》。\n", name);
            } else if (deleteSongFromList(head, name)) {
                printf("已删除《%s》。\n", name);
            }
            break;
        case 3:
            readLine("要修改的歌名：", name, MAX_NAME_LEN);
            if (modifySongInList(*head, name)) {
                printf("修改完成。\n");
            } else {
                printf("歌曲库中没有《%s》。\n", name);
            }
            break;
        case 4: {
            ListNode *found;
            readLine("要查询的歌名：", name, MAX_NAME_LEN);
            found = findSongInList(*head, name);
            if (found == NULL) {
                printf("歌曲库中没有《%s》。\n", name);
            } else {
                printf("查询结果：%s - %s（专辑：%s）\n",
                       found->song.name, found->song.singer, found->song.album);
            }
            break;
        }
        case 5:
            displayAllSongs(*head);
            break;
        case 6:
            sortSongsByName(*head);
            printf("已按歌名排序（strcmp 字节序）。\n");
            displayAllSongs(*head);
            break;
        case 7: {
            ListNode *found;
            readLine("要加入播放队列的歌名：", name, MAX_NAME_LEN);
            found = findSongInList(*head, name);
            if (found == NULL) {
                printf("歌曲库中没有《%s》。\n", name);
            } else {
                enqueue(queue, &found->song);
            }
            break;
        }
        case 0:
            return;
        default:
            printf("[提示] 没有这个选项。\n");
            break;
        }
    }
}

static void queueMenu(ListNode **head, Queue *queue, Stack *history)
{
    int choice;
    char name[MAX_NAME_LEN];

    for (;;) {
        printf("\n----- 播放队列管理 -----\n");
        printf("1. 按歌名加入队列  2. 播放下一首\n");
        printf("3. 显示播放队列    4. 打乱播放队列\n");
        printf("5. 清空播放队列    0. 返回上级\n");
        if (!readInt("请选择：", &choice)) {
            printf("[提示] 请输入数字选项。\n");
            continue;
        }
        switch (choice) {
        case 1: {
            ListNode *found;
            readLine("要加入播放队列的歌名：", name, MAX_NAME_LEN);
            found = findSongInList(*head, name);
            if (found == NULL) {
                printf("歌曲库中没有《%s》。\n", name);
            } else {
                enqueue(queue, &found->song);
            }
            break;
        }
        case 2: {
            Song song;
            if (dequeue(queue, &song)) {
                push(history, &song);
            }
            break;
        }
        case 3:
            displayQueue(queue);
            break;
        case 4:
            shuffleQueue(queue);
            displayQueue(queue);
            break;
        case 5:
            clearQueue(queue);
            printf("播放队列已清空。\n");
            break;
        case 0:
            return;
        default:
            printf("[提示] 没有这个选项。\n");
            break;
        }
    }
}

static void historyMenu(Stack *history)
{
    int choice;

    for (;;) {
        printf("\n----- 播放历史 -----\n");
        printf("1. 显示播放历史    2. 查看最近播放\n");
        printf("3. 撤销最近记录    4. 清空播放历史\n");
        printf("0. 返回上级\n");
        if (!readInt("请选择：", &choice)) {
            printf("[提示] 请输入数字选项。\n");
            continue;
        }
        switch (choice) {
        case 1:
            displayStack(history);
            break;
        case 2: {
            Song song;
            if (peekStack(history, &song)) {
                printf("最近播放的是：%s - %s\n", song.name, song.singer);
            } else {
                printf("播放历史为空。\n");
            }
            break;
        }
        case 3: {
            Song song;
            if (pop(history, &song)) {
                printf("已撤销最近一条播放记录：%s - %s\n", song.name, song.singer);
            } else {
                printf("播放历史为空，无法撤销。\n");
            }
            break;
        }
        case 4:
            clearStack(history);
            printf("播放历史已清空。\n");
            break;
        case 0:
            return;
        default:
            printf("[提示] 没有这个选项。\n");
            break;
        }
    }
}

/* ============================== 主程序 ============================== */

int main(void)
{
    ListNode *library = NULL;
    Queue playQueue;
    Stack history;
    int choice;

    srand((unsigned int)time(NULL));
    initQueue(&playQueue);
    initStack(&history);

    printf("==========================================\n");
    printf("         简易音乐播放器（C 语言版）\n");
    printf("  链表歌曲库 + 链式队列 + 双队列模拟栈\n");
    printf("==========================================\n");

    for (;;) {
        printf("\n===== 主菜单 =====\n");
        printf("1. 歌曲库管理\n");
        printf("2. 播放队列管理\n");
        printf("3. 播放历史\n");
        printf("4. 播放队列中的下一首\n");
        printf("5. 从歌曲库随机播放\n");
        printf("0. 退出\n");
        if (!readInt("请选择：", &choice)) {
            printf("[提示] 请输入数字选项。\n");
            continue;
        }
        switch (choice) {
        case 1:
            songMenu(&library, &playQueue);
            break;
        case 2:
            queueMenu(&library, &playQueue, &history);
            break;
        case 3:
            historyMenu(&history);
            break;
        case 4: {
            Song song;
            if (dequeue(&playQueue, &song)) {
                push(&history, &song);
            }
            break;
        }
        case 5: {
            Song song;
            if (getRandomSong(library, &song)) {
                playSong(&song, &history);
            } else {
                printf("歌曲库为空，请先添加歌曲。\n");
            }
            break;
        }
        case 0:
            clearSongList(&library);
            clearQueue(&playQueue);
            clearStack(&history);
            printf("已释放全部内存，再见！\n");
            return 0;
        default:
            printf("[提示] 没有这个选项。\n");
            break;
        }
    }
}
