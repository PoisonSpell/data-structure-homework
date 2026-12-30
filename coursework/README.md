# 数据结构课程作业（C 语言）

本仓库是数据结构课程的两次课程设计，均为单文件 C 程序，可直接用 gcc 编译运行。

| 目录 | 内容 | 主要数据结构 | 对应教程 |
|---|---|---|---|
| [`music-player/`](music-player/music_player.c) | 简易音乐播放器 | 单链表 + 链式队列 + 链式栈 | 《C版本-音乐播放器实现步骤》 |
| [`comment-system/`](comment-system/comment_system.c) | 模拟抖音评论系统 | 多叉树（森林），子节点动态数组 | 《模拟抖音评论系统实现》 |

教程原文（飞书文档）：

- 音乐播放器：<https://my.feishu.cn/docx/Mr0sdSCYvojdE3x4sWucH3h7nwd>
- 评论系统：<https://my.feishu.cn/docx/EeUJdgovfoOhdzxTxklcG1KInse>

两个程序都按教程的推进顺序实现：先搭项目骨架与常量宏，再定义数据结构，然后逐个写操作函数，最后用菜单把功能串进主循环；每个阶段的功能都在下面的表格里对应到具体代码。

---

## 一、简易音乐播放器

源码：[`music-player/music_player.c`](music-player/music_player.c)

### 数据结构（教程第二阶段）

```
歌曲列表（单链表）   ListNode: Song + next
播放队列（链式队列） Queue: front + rear + size，节点为 QueueNode
播放历史（链式栈）   Stack: top + size，节点为 StackNode
```

- `Song` 三个字段与教程步骤 2.1 一致；链表尾插，删除和排序需要二级指针 `ListNode **` 才能改到调用方的头指针。
- 播放队列：`rear` 入队、`front` 出队；出队到空时 `front` 与 `rear` 同时置空。
- 播放历史：`top` 指向最新一条，`push` 头插、`pop` 头删，后进先出。

### 功能与菜单（教程第七阶段）

主菜单 5 项：歌曲管理、播放队列管理、播放历史查看、播放歌曲（从队列中播放）、随机播放（从歌曲列表中随机选择）。

| 菜单 | 操作 |
|---|---|
| 歌曲管理 | 添加、删除、修改（回车保持原值）、查询、显示所有、按名称排序 |
| 播放队列管理 | 添加歌曲到播放队列、显示、清空、随机打乱（Fisher-Yates） |
| 播放历史 | 显示（最后播放的在最上面） |

### 与教程阶段对应

| 阶段 | 内容 | 落点 |
|---|---|---|
| 一 | 头文件 + 宏定义（`MAX_NAME_LEN` / `MAX_ARTIST_LEN` / `MAX_ALBUM_LEN` = 100） | 文件头 |
| 二 | `Song` / `ListNode` / `QueueNode` + `Queue` / `StackNode` + `Stack` | 数据结构区 |
| 三 | `createListNode`、`addSongToList`、`findSongInList`、`deleteSongFromList`、`displayAllSongs`、`modifySongInList`、`sortSongsByName` | 链表操作区 |
| 四 | `initQueue`、`enqueue`、`dequeue`、`displayQueue`、`clearQueue`、`shuffleQueue` | 队列操作区 |
| 五 | `initStack`、`push`、`pop`、`displayStack`、`clearStack` | 栈操作区 |
| 六 | `inputSong`、`getListLength`、`getRandomSong` | 辅助函数区 |
| 七 | `showMainMenu`、`showSongMenu`、`showQueueMenu` | 菜单区 |
| 八 | `main` 主循环（嵌套子菜单、退出时释放链表/队列/栈） | 文件末尾 |
| 九 | 编译运行与提交命令 | README 与文件尾注释 |

### 编译运行

按教程第九阶段（Windows + MinGW）：

```bash
gcc music_player.c -o music_player.exe -fexec-charset=GBK
./music_player.exe
```

Linux / macOS（终端为 UTF-8）：

```bash
gcc -Wall -Wextra music_player.c -o music_player
./music_player
```

教程的提交命令（仓库根目录执行）：

```bash
git add .
git commit -m "music play"
git push origin master
```

教程原文推送 `master`；本仓库默认分支是 `main`，实际提交时最后一行用 `git push origin main`。

### 与教程原文的差异（均为可编译 / 可运行性修正）

| # | 教程写法 | 本项目 | 原因 |
|---|---|---|---|
| 1 | 宏 `MAX_*_LEN` 为 100，`Song` 字段 `char[50]`，`inputSong` 按 100 读入 | 字段仍为 `char[50]`，`inputSong` 按 `sizeof(字段)` 读入 | 按 100 读入 50 字节字段会缓冲区溢出 |
| 2 | `dequeue` / `clearQueue` / `clearStack` 未校验队列、栈指针本身 | 增加 `queue == NULL` / `stack == NULL` 判断 | 步骤 4.3、4.5 注释要求"判断入参" |
| 3 | 主菜单 case 5「随机播放」调用 `shuffleQueue` | 调用 `getRandomSong` 播放并压入播放历史 | 附录列出 `getRandomSong` 但正文未实现，且菜单文案是"从歌曲列表中随机选择" |
| 4 | `modifySongInList` 只实现名称，歌手 / 专辑用注释省略 | 三个字段都实现 | 步骤 3.6 的"类似地处理歌手和专辑" |
| 5 | `scanf("%d")` 后直接 `getchar()`，输入非数字会反复空转 | 判断 `scanf` 返回值，清空本行后重试 | 保证脚本化自测不会卡死 |
| 6 | 表格用 `%-30s` 按字节补齐 | 保留原写法 | 与教程一致；中文列会错位，见已知限制 |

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

- 音乐播放器：添加 3 首 → 显示 → 排序 → 查询 → 修改（改名，歌手/专辑回车保持）→ 删除 → 加入播放队列 → 显示 → 打乱 → 播放下一首 → 查看历史 → 随机播放 → 退出释放内存，共 12 条断言；
- 评论系统：发布主评论 → 连续回复到第 4 层被拒绝 → 点赞 → 查看全部 → 按作者搜索 → 后序遍历 → 统计 → 删除子树 → 统计。

此外开发过程中用 `-fsanitize=address,undefined` 跑过同样的操作序列，无内存错误、无未定义行为、退出时无内存泄漏。

---

## 四、已知限制

- 排序用 `strcmp`，即字节序而非拼音序（如「夜曲」排在「晴天」前）。
- 表格按教程用 `%-30s` 按字节补齐，中文列会错位（GBK 下每汉字 2 字节、UTF-8 下 3 字节，都不是显示列宽）。
- `Song` 每个字段上限 50 字节，超长输入会被截断；`MAX_*_LEN` 仍是教程定义的 100，用于输入缓冲区。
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
