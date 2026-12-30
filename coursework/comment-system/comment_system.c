/*
 * 数据结构课程设计 2：模拟抖音评论系统
 * ------------------------------------------------------------
 * 用多叉树表示「主评论 - 回复 - 回复的回复」的嵌套关系：
 *   · 每条评论是一个 CommentNode，回复是它的子节点；
 *   · 所有主评论构成一个森林（CommentSystem.roots）；
 *   · 子节点用动态数组存放，容量不足时按 2 倍扩容。
 *
 * 功能：发布主评论、回复评论、先序/后序遍历、按 ID 查找、按作者搜索、
 *       点赞、删除（连同整棵回复子树）、统计。
 *
 * 编译：gcc -Wall -Wextra comment_system.c -o comment_system
 * 运行：./comment_system
 * 说明：Windows 控制台若为 GBK，编译时追加 -fexec-charset=GBK
 * ------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTENT_LEN        512  /* 评论内容长度（含 '\0'） */
#define MAX_AUTHOR_LEN          64  /* 作者名长度（含 '\0'） */
#define MAX_DEPTH                3  /* 最大嵌套深度：0=主评论，1~3=回复层 */
#define INIT_CHILDREN_CAPACITY   4  /* 子节点数组初始容量 */

/* ============================== 数据结构 ============================== */

typedef struct CommentNode {
    int id;                             /* 全局唯一编号，从 1 开始 */
    char author[MAX_AUTHOR_LEN];        /* 作者 */
    char content[MAX_CONTENT_LEN];      /* 评论内容 */
    int likes;                          /* 点赞数 */
    int depth;                          /* 所在层级，主评论为 0 */
    struct CommentNode *parent;         /* 父评论，主评论为 NULL */
    struct CommentNode **children;      /* 子评论（回复）动态数组 */
    int childCount;                     /* 已有回复数 */
    int childCapacity;                  /* 子数组容量 */
} CommentNode;

typedef struct {
    CommentNode **roots;                /* 森林：所有主评论 */
    int rootCount;
    int rootCapacity;
    int nextId;                         /* 下一个可用编号 */
    int totalCount;                     /* 全部评论（含回复）总数 */
} CommentSystem;

/* ============================== 输入辅助 ============================== */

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
        /* 丢弃超长部分，避免污染下一次输入 */
    }
}

static int readInt(const char *prompt, int *value)
{
    char line[32];
    char extra;

    readLine(prompt, line, sizeof(line));
    return sscanf(line, "%d %c", value, &extra) == 1;
}

/* ============================== 基本操作 ============================== */

static void initCommentSystem(CommentSystem *sys)
{
    sys->roots = NULL;
    sys->rootCount = 0;
    sys->rootCapacity = 0;
    sys->nextId = 1;
    sys->totalCount = 0;
}

/*
 * 创建评论节点：只负责申请内存与拷贝字段，
 * 挂到哪个父节点由 addRootComment / addReply 决定。
 */
static CommentNode *createCommentNode(int id, const char *author,
                                      const char *content, int depth)
{
    CommentNode *node = (CommentNode *)malloc(sizeof(CommentNode));

    if (node == NULL) {
        printf("[错误] 内存不足，评论创建失败。\n");
        return NULL;
    }
    node->children = (CommentNode **)malloc(
        sizeof(CommentNode *) * INIT_CHILDREN_CAPACITY);
    if (node->children == NULL) {
        printf("[错误] 内存不足，评论创建失败。\n");
        free(node);
        return NULL;
    }
    node->id = id;
    snprintf(node->author, MAX_AUTHOR_LEN, "%s", author);
    snprintf(node->content, MAX_CONTENT_LEN, "%s", content);
    node->likes = 0;
    node->depth = depth;
    node->parent = NULL;
    node->childCount = 0;
    node->childCapacity = INIT_CHILDREN_CAPACITY;
    return node;
}

/* 子节点数组扩容，成功返回 1 */
static int growChildren(CommentNode *node)
{
    int newCapacity = node->childCapacity * 2;
    CommentNode **grown = (CommentNode **)realloc(
        node->children, sizeof(CommentNode *) * (size_t)newCapacity);

    if (grown == NULL) {
        printf("[错误] 内存不足，无法继续添加回复。\n");
        return 0;
    }
    node->children = grown;
    node->childCapacity = newCapacity;
    return 1;
}

/* 发布主评论，成功返回评论编号，失败返回 0 */
static int addRootComment(CommentSystem *sys, const char *author,
                          const char *content)
{
    CommentNode *node;

    if (sys->rootCount == sys->rootCapacity) {
        int newCapacity = sys->rootCapacity == 0 ? 4 : sys->rootCapacity * 2;
        CommentNode **grown = (CommentNode **)realloc(
            sys->roots, sizeof(CommentNode *) * (size_t)newCapacity);
        if (grown == NULL) {
            printf("[错误] 内存不足，无法发布主评论。\n");
            return 0;
        }
        sys->roots = grown;
        sys->rootCapacity = newCapacity;
    }
    node = createCommentNode(sys->nextId, author, content, 0);
    if (node == NULL) {
        return 0;
    }
    sys->roots[sys->rootCount++] = node;
    sys->totalCount++;
    return sys->nextId++;
}

/* 按编号查找评论（先序遍历整片森林） */
static CommentNode *findInSubtree(CommentNode *node, int id)
{
    CommentNode *found;

    if (node == NULL) {
        return NULL;
    }
    if (node->id == id) {
        return node;
    }
    for (int i = 0; i < node->childCount; i++) {
        found = findInSubtree(node->children[i], id);
        if (found != NULL) {
            return found;
        }
    }
    return NULL;
}

static CommentNode *findCommentById(CommentSystem *sys, int id)
{
    for (int i = 0; i < sys->rootCount; i++) {
        CommentNode *found = findInSubtree(sys->roots[i], id);
        if (found != NULL) {
            return found;
        }
    }
    return NULL;
}

/* 回复某条评论，成功返回新评论编号，失败返回 0 */
static int addReply(CommentSystem *sys, int parentId, const char *author,
                    const char *content)
{
    CommentNode *parent = findCommentById(sys, parentId);
    CommentNode *node;

    if (parent == NULL) {
        printf("找不到编号为 #%d 的评论。\n", parentId);
        return 0;
    }
    if (parent->depth >= MAX_DEPTH) {
        printf("已到达最大嵌套深度（%d 层回复），不能再回复 #%d。\n",
               MAX_DEPTH, parentId);
        return 0;
    }
    if (parent->childCount == parent->childCapacity && !growChildren(parent)) {
        return 0;
    }
    node = createCommentNode(sys->nextId, author, content, parent->depth + 1);
    if (node == NULL) {
        return 0;
    }
    node->parent = parent;
    parent->children[parent->childCount++] = node;
    sys->totalCount++;
    return sys->nextId++;
}

/* ============================== 遍历与显示 ============================== */

static void printIndent(int depth, const char *branch)
{
    for (int i = 0; i < depth; i++) {
        printf("    ");
    }
    if (branch != NULL) {
        printf("%s", branch);
    }
}

/* 显示单条评论（按层级缩进） */
static void displayComment(const CommentNode *node)
{
    if (node == NULL) {
        return;
    }
    printIndent(node->depth, node->depth > 0 ? "└─ " : NULL);
    printf("#%d %s  赞:%d\n", node->id, node->author, node->likes);
    printIndent(node->depth, node->depth > 0 ? "   " : "   ");
    printf("%s\n", node->content);
}

/* 先序遍历：先显示自己，再依次显示每棵回复子树 */
static void preOrderTraverse(const CommentNode *node)
{
    if (node == NULL) {
        return;
    }
    displayComment(node);
    for (int i = 0; i < node->childCount; i++) {
        preOrderTraverse(node->children[i]);
    }
}

/* 后序遍历：先显示全部回复，最后显示自己（自底向上，可用于统计与释放） */
static void postOrderTraverse(const CommentNode *node)
{
    if (node == NULL) {
        return;
    }
    for (int i = 0; i < node->childCount; i++) {
        postOrderTraverse(node->children[i]);
    }
    printIndent(node->depth, "· ");
    printf("#%d %s（直接回复 %d 条）\n", node->id, node->author, node->childCount);
}

/* 显示整片森林 */
static void displayAllComments(const CommentSystem *sys)
{
    if (sys->totalCount == 0) {
        printf("\n还没有任何评论。\n");
        return;
    }
    printf("\n全部评论（共 %d 条，其中主评论 %d 条、回复 %d 条）：\n",
           sys->totalCount, sys->rootCount, sys->totalCount - sys->rootCount);
    printf("----------------------------------------\n");
    for (int i = 0; i < sys->rootCount; i++) {
        preOrderTraverse(sys->roots[i]);
        printf("----------------------------------------\n");
    }
}

/* ============================== 查找与统计 ============================== */

/* 统计以 node 为根的子树共有多少条评论（含自己） */
static int countComments(const CommentNode *node)
{
    int total;

    if (node == NULL) {
        return 0;
    }
    total = 1;
    for (int i = 0; i < node->childCount; i++) {
        total += countComments(node->children[i]);
    }
    return total;
}

/* 最大层级：没有评论返回 -1 */
static int getMaxDepthInSubtree(const CommentNode *node)
{
    int deepest = node->depth;

    for (int i = 0; i < node->childCount; i++) {
        int childDepth = getMaxDepthInSubtree(node->children[i]);
        if (childDepth > deepest) {
            deepest = childDepth;
        }
    }
    return deepest;
}

static int getMaxDepth(const CommentSystem *sys)
{
    int deepest = -1;

    for (int i = 0; i < sys->rootCount; i++) {
        int depth = getMaxDepthInSubtree(sys->roots[i]);
        if (depth > deepest) {
            deepest = depth;
        }
    }
    return deepest;
}

static void displayStatistics(const CommentSystem *sys)
{
    printf("\n===== 评论统计 =====\n");
    printf("主评论数：%d\n", sys->rootCount);
    printf("评论总数（含回复）：%d\n", sys->totalCount);
    printf("回复总数：%d\n", sys->totalCount - sys->rootCount);
    printf("最大嵌套深度：%d 层%s\n", getMaxDepth(sys),
           getMaxDepth(sys) < 0 ? "（暂无评论）" : "");
    printf("下一个可用编号：#%d\n", sys->nextId);
}

static int likeComment(CommentSystem *sys, int id)
{
    CommentNode *node = findCommentById(sys, id);

    if (node == NULL) {
        printf("找不到编号为 #%d 的评论。\n", id);
        return 0;
    }
    node->likes++;
    printf("已为 #%d %s 的评论点赞，当前赞数：%d\n",
           node->id, node->author, node->likes);
    return 1;
}

/* 按作者搜索，返回命中的评论条数 */
static int searchInSubtree(const CommentNode *node, const char *author)
{
    int hits = 0;

    if (node == NULL) {
        return 0;
    }
    if (strcmp(node->author, author) == 0) {
        displayComment(node);
        hits++;
    }
    for (int i = 0; i < node->childCount; i++) {
        hits += searchInSubtree(node->children[i], author);
    }
    return hits;
}

static void searchByAuthor(const CommentSystem *sys, const char *author)
{
    int found = 0;

    if (sys->totalCount == 0) {
        printf("还没有任何评论。\n");
        return;
    }
    printf("\n作者「%s」的评论：\n", author);
    for (int i = 0; i < sys->rootCount; i++) {
        found += searchInSubtree(sys->roots[i], author);
    }
    if (found == 0) {
        printf("没有找到该作者的评论。\n");
    } else {
        printf("共找到 %d 条。\n", found);
    }
}

/* ============================== 删除与释放 ============================== */

static void freeCommentTree(CommentNode *node)
{
    if (node == NULL) {
        return;
    }
    for (int i = 0; i < node->childCount; i++) {
        freeCommentTree(node->children[i]);
    }
    free(node->children);
    free(node);
}

/*
 * 删除一条评论：连同它下面的整棵回复子树一起删除。
 * 返回被删除的评论条数，找不到返回 -1。
 */
static int deleteComment(CommentSystem *sys, int id)
{
    CommentNode *node = findCommentById(sys, id);
    CommentNode *parent;
    int removed;

    if (node == NULL) {
        return -1;
    }
    removed = countComments(node);
    parent = node->parent;
    if (parent == NULL) {
        for (int i = 0; i < sys->rootCount; i++) {
            if (sys->roots[i] == node) {
                for (int j = i; j < sys->rootCount - 1; j++) {
                    sys->roots[j] = sys->roots[j + 1];
                }
                sys->rootCount--;
                break;
            }
        }
    } else {
        for (int i = 0; i < parent->childCount; i++) {
            if (parent->children[i] == node) {
                for (int j = i; j < parent->childCount - 1; j++) {
                    parent->children[j] = parent->children[j + 1];
                }
                parent->childCount--;
                break;
            }
        }
    }
    freeCommentTree(node);
    sys->totalCount -= removed;
    return removed;
}

static void freeCommentSystem(CommentSystem *sys)
{
    for (int i = 0; i < sys->rootCount; i++) {
        freeCommentTree(sys->roots[i]);
    }
    free(sys->roots);
    sys->roots = NULL;
    sys->rootCount = 0;
    sys->rootCapacity = 0;
    sys->totalCount = 0;
}

/* ============================== 菜单与主程序 ============================== */

static void postComment(CommentSystem *sys)
{
    char author[MAX_AUTHOR_LEN];
    char content[MAX_CONTENT_LEN];
    int id;

    readLine("作者：", author, MAX_AUTHOR_LEN);
    readLine("内容：", content, MAX_CONTENT_LEN);
    if (author[0] == '\0' || content[0] == '\0') {
        printf("[提示] 作者和内容都不能为空，已取消。\n");
        return;
    }
    id = addRootComment(sys, author, content);
    if (id != 0) {
        printf("主评论发布成功，编号 #%d。\n", id);
    }
}

static void replyComment(CommentSystem *sys)
{
    char author[MAX_AUTHOR_LEN];
    char content[MAX_CONTENT_LEN];
    int parentId;
    int id;

    if (!readInt("要回复的评论编号：", &parentId)) {
        printf("[提示] 请输入数字编号。\n");
        return;
    }
    readLine("作者：", author, MAX_AUTHOR_LEN);
    readLine("内容：", content, MAX_CONTENT_LEN);
    if (author[0] == '\0' || content[0] == '\0') {
        printf("[提示] 作者和内容都不能为空，已取消。\n");
        return;
    }
    id = addReply(sys, parentId, author, content);
    if (id != 0) {
        printf("回复成功，编号 #%d。\n", id);
    }
}

static void viewComment(CommentSystem *sys)
{
    int id;
    CommentNode *node;

    if (!readInt("要查看的评论编号：", &id)) {
        printf("[提示] 请输入数字编号。\n");
        return;
    }
    node = findCommentById(sys, id);
    if (node == NULL) {
        printf("找不到编号为 #%d 的评论。\n", id);
        return;
    }
    printf("\n该评论及其全部回复：\n");
    preOrderTraverse(node);
    printf("该子树共 %d 条评论。\n", countComments(node));
}

static void removeComment(CommentSystem *sys)
{
    int id;
    int removed;

    if (!readInt("要删除的评论编号：", &id)) {
        printf("[提示] 请输入数字编号。\n");
        return;
    }
    removed = deleteComment(sys, id);
    if (removed < 0) {
        printf("找不到编号为 #%d 的评论。\n", id);
    } else {
        printf("已删除 #%d 及其回复，共 %d 条。\n", id, removed);
    }
}

static void searchComment(CommentSystem *sys)
{
    char author[MAX_AUTHOR_LEN];

    readLine("要搜索的作者：", author, MAX_AUTHOR_LEN);
    if (author[0] == '\0') {
        printf("[提示] 作者不能为空。\n");
        return;
    }
    searchByAuthor(sys, author);
}

int main(void)
{
    CommentSystem sys;
    int choice;

    initCommentSystem(&sys);
    printf("==========================================\n");
    printf("        模拟抖音评论系统（多叉树版）\n");
    printf("==========================================\n");

    for (;;) {
        printf("\n===== 主菜单 =====\n");
        printf("1. 发布主评论\n");
        printf("2. 回复评论\n");
        printf("3. 查看全部评论\n");
        printf("4. 点赞评论\n");
        printf("5. 按编号查看评论\n");
        printf("6. 按作者搜索\n");
        printf("7. 删除评论（含全部回复）\n");
        printf("8. 查看统计\n");
        printf("9. 后序遍历（先子后父）\n");
        printf("0. 退出\n");
        if (!readInt("请选择：", &choice)) {
            printf("[提示] 请输入数字选项。\n");
            continue;
        }
        switch (choice) {
        case 1:
            postComment(&sys);
            break;
        case 2:
            replyComment(&sys);
            break;
        case 3:
            displayAllComments(&sys);
            break;
        case 4: {
            int id;
            if (readInt("要点赞的评论编号：", &id)) {
                likeComment(&sys, id);
            } else {
                printf("[提示] 请输入数字编号。\n");
            }
            break;
        }
        case 5:
            viewComment(&sys);
            break;
        case 6:
            searchComment(&sys);
            break;
        case 7:
            removeComment(&sys);
            break;
        case 8:
            displayStatistics(&sys);
            break;
        case 9:
            if (sys.totalCount == 0) {
                printf("还没有任何评论。\n");
            } else {
                printf("\n后序遍历（先子后父）：\n");
                for (int i = 0; i < sys.rootCount; i++) {
                    postOrderTraverse(sys.roots[i]);
                }
            }
            break;
        case 0:
            freeCommentSystem(&sys);
            printf("已释放全部内存，再见！\n");
            return 0;
        default:
            printf("[提示] 没有这个选项。\n");
            break;
        }
    }
}
