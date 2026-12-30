# 数据结构课程作业（C 语言）

本仓库是数据结构课程的两次课程设计，均为单文件 C 程序，可直接用 gcc 编译运行。

| 目录 | 内容 | 主要数据结构 | 对应教程 |
|---|---|---|---|
| [`music-player/`](music-player/music_player.c) | 简易音乐播放器 | 单链表 + 链式队列 + 两个队列模拟的栈 | 《C版本-音乐播放器实现步骤》 |
| [`comment-system/`](comment-system/comment_system.c) | 模拟抖音评论系统 | 多叉树（森林），子节点动态数组 | 《模拟抖音评论系统实现》 |

教程原文（飞书文档）：

- 音乐播放器：<https://my.feishu.cn/docx/Mr0sdSCYvojdE3x4sWucH3h7nwd>
- 评论系统：<https://my.feishu.cn/docx/EeUJdgovfoOhdzxTxklcG1KInse>

两个程序都按教程的推进顺序实现：先搭项目骨架与常量宏，再定义数据结构，然后逐个写操作函数，最后用菜单把功能串进主循环；每个阶段的功能都在下面的表格里对应到具体代码。

---

## 一、简易音乐播放器

源码：[`music-player/music_player.c`](music-player/music_player.c)

### 数据结构

```
歌曲库（单链表）      ListNode: Song + next
播放队列（链式队列）  Queue: front + rear + size，节点为 QueueNode
播放历史（双队列栈）  Stack: in（数据队列）+ tmp（中转队列）+ size
```

- **歌曲库**用单链表，尾插保持添加顺序；删除头节点时用 `ListNode **` 才能改到调用方的头指针。
- **播放队列**用链式队列，`front` 出队、`rear` 入队；队列删空时必须把 `rear` 一并置空。
- **播放历史**按教程要求用**两个队列模拟一个栈**：新记录进 `in` 的队尾；`pop` 把前 n-1 个搬到 `tmp`，剩下那个出队，再交换两个队列；`peek` 取完栈顶要先搬回其余元素、再把栈顶补到队尾，顺序才不会翻转。
- 播放历史最多保留 `MAX_HISTORY`（50）条，超出时丢弃最早的一条。

### 功能

| 模块 | 操作 |
|---|---|
| 歌曲库 | 添加、删除、修改（回车保留原值）、按歌名查询、显示全部、按歌名排序（冒泡）、加入播放队列 |
| 播放队列 | 按歌名加入、播放下一首（出队并入历史）、显示、Fisher-Yates 打乱、清空 |
| 播放历史 | 显示（最新在最上面）、查看最近播放（peek）、撤销最近一条（pop）、清空 |
| 其他 | 从歌曲库随机播放、退出时释放全部堆内存 |

### 编译运行

```bash
cd music-player
gcc -Wall -Wextra music_player.c -o music_player
./music_player
```

Windows + MinGW 控制台为 GBK 时，编译追加 `-fexec-charset=GBK`，否则中文显示为乱码。

### 实现要点

- 所有输入走 `fgets` + `sscanf`，不用裸 `scanf("%d")`，避免残留换行导致后续读串为空；输入超长时会丢弃本行剩余字符。
- 栈内部搬运数据用 `enqueueQuiet` / `dequeueQuiet`，不打印提示，避免刷屏。
- 表格输出按 UTF-8 码点估算显示宽度（中文算 2 列），解决 `printf("%-20s")` 按字节补齐导致的中文列错位。

---

## 二、模拟抖音评论系统

源码：[`comment-system/comment_system.c`](comment-system/comment_system.c)

### 数据结构

```c
typedef struct CommentNode {
    int id;                        /* 全局唯一编号 */
    char author[MAX_AUTHOR_LEN];
    char content[MAX_CONTENT_LEN];
    int likes;                     /* 点赞数 */
    int depth;                     /* 0 = 主评论 */
    struct CommentNode *parent;    /* 父评论，主评论为 NULL */
    struct CommentNode **children; /* 回复动态数组 */
    int childCount;
    int childCapacity;
} CommentNode;

typedef struct {
    CommentNode **roots;           /* 森林：多条主评论 */
    int rootCount;
    int rootCapacity;
    int nextId;
    int totalCount;
} CommentSystem;
```

- 每条评论是树上一个节点，回复是它的子节点，因此「评论 → 回复 → 回复的回复」自然形成多叉树；所有主评论组成一片森林。
- 子节点用动态数组存放，容量不足时按 2 倍 `realloc`；`parent` 指针让删除时能 O(1) 定位到父节点。
- 嵌套深度上限 `MAX_DEPTH = 3`：主评论 0 层，最深可到 3 层回复，第 4 层拒绝。

### 功能

| 功能 | 对应实现 |
|---|---|
| 发布主评论 | `addRootComment`（森林根数组扩容 + 尾插） |
| 回复评论 | `addReply`（查找父节点、校验深度、子数组扩容、挂接） |
| 查看全部评论 | `displayAllComments` + `preOrderTraverse`（先序，按层级缩进） |
| 后序遍历 | `postOrderTraverse`（先子后父，与释放/统计的自底向上顺序一致） |
| 按编号查看 | `findCommentById`（递归先序查找）+ 子树遍历 |
| 按作者搜索 | `searchInSubtree`（递归收集全部命中） |
| 点赞 | `likeComment` |
| 删除 | `deleteComment`（先统计子树条数，从父数组/森林中摘除，再递归 `free`） |
| 统计 | 主评论数、评论总数、回复数、最大嵌套深度、下一个可用编号 |

### 编译运行

```bash
cd comment-system
gcc -Wall -Wextra comment_system.c -o comment_system
./comment_system
```

### 实现要点

- 递归遍历是核心：`preOrderTraverse` 负责「显示」，`postOrderTraverse` 负责体现「自底向上」的顺序，`freeCommentTree` 与 `deleteComment` 的计数都依赖同样的递归结构。
- 删除一条评论会连同它下面的整棵回复子树一起删除，删除前先用 `countComments` 算出受影响条数，同步更新 `totalCount`。
- 编号由 `CommentSystem.nextId` 统一分配，删除后不回收，避免编号复用造成误操作。

---

## 三、测试

```bash
bash tests/smoke_test.sh
```

脚本会用 `-Wall -Wextra` 编译两个程序，喂入脚本化的操作序列，并断言关键输出：

- 音乐播放器：添加 3 首 → 显示 → 排序 → 加入播放队列 → 打乱 → 播放下一首 → 播放历史显示/peek/pop → 随机播放 → 退出释放内存；
- 评论系统：发布主评论 → 连续回复到第 4 层被拒绝 → 点赞 → 查看全部 → 按作者搜索 → 后序遍历 → 统计 → 删除子树 → 统计。

此外开发过程中用 `-fsanitize=address,undefined` 跑过同样的操作序列，无内存错误、无未定义行为、退出时无内存泄漏。

---

## 四、已知限制

- 排序用 `strcmp`，即字节序而非拼音序（如「夜曲」排在「晴天」前）。
- 中文列宽按码点估算（CJK 记 2 列），个别符号可能与终端实际渲染略有偏差。
- 数据只存在内存里，程序退出即清空；题目未要求文件持久化。
- 评论内容上限 512 字节、作者名上限 64 字节，超出部分会被截断。

---

## 五、仓库结构

```
.
├── README.md
├── music-player/
│   └── music_player.c
├── comment-system/
│   └── comment_system.c
└── tests/
    └── smoke_test.sh
```
