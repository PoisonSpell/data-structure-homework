# 数据结构课程作业（C 语言）

本目录是数据结构课程前两次课程设计（均为单文件 C 程序，可直接用 gcc 编译运行）的说明。
第三次作业《天之痕》课业（题 01、04~08）在 [`scar-of-sky/`](scar-of-sky/README.md)。

| 目录 | 内容 | 主要数据结构 | 对应教程 |
|---|---|---|---|
| [`music-play/`](music-play/music_player.c) | 简易音乐播放器 | 单链表 + 链式队列 + 链式栈 | 《C版本-音乐播放器实现步骤》 |
| [`comment-system/`](comment-system/comment_system.c) | 模拟抖音评论系统 | 多叉树（森林），子节点动态数组 | 《模拟抖音评论系统实现》 |

教程原文（飞书文档）：

- 音乐播放器：<https://my.feishu.cn/docx/Mr0sdSCYvojdE3x4sWucH3h7nwd>
- 评论系统：<https://my.feishu.cn/docx/EeUJdgovfoOhdzxTxklcG1KInse>

两个程序都按教程的推进顺序实现：先搭项目骨架与常量宏，再定义数据结构，然后逐个写操作函数，最后用菜单把功能串进主循环；每个阶段的功能都在下面的表格里对应到具体代码。

---

## 一、简易音乐播放器

源码：[`music-play/music_player.c`](music-play/music_player.c)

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

### 数据结构（教程第二阶段）

```c
typedef struct CommentNode {
    int id;                          // 评论ID（唯一标识）
    char content[MAX_CONTENT_LEN];   // 评论内容（512）
    char author[MAX_AUTHOR_LEN];     // 作者名称（64）
    time_t timestamp;                // 时间戳
    int likeCount;                   // 点赞数
    struct CommentNode* parent;      // 父节点（NULL 表示主评论）
    struct CommentNode** children;   // 子节点动态数组
    int childCount;
    int childCapacity;
    int depth;                       // 嵌套深度（0 = 主评论）
} CommentNode;

typedef struct {
    CommentNode** rootComments;      // 主评论数组（森林）
    int rootCount;
    int rootCapacity;
    int nextId;                      // 下一个可用ID
} CommentSystem;
```

- 子节点数组初始容量 `INIT_CHILDREN_CAPACITY = 4`，不够时按 2 倍 `realloc`。
- `MAX_DEPTH = 3`：主评论 0 层，最深 3 层回复，第 4 层拒绝添加。
- 所有主评论挂在 `rootComments` 数组里，每棵子树是一棵树，整体构成森林；`nextId` 从 1 开始自增分配唯一 ID。

### 功能与菜单（教程第八阶段）

主菜单 7 项：添加主评论、添加回复、显示所有评论、查找评论、删除评论、点赞评论、统计信息；查找子菜单 3 项：根据 ID 查找、根据作者查找、返回主菜单。

| 菜单 | 操作 | 关键函数 |
|---|---|---|
| 添加主评论 | 输入内容与作者，挂到森林 | `createCommentNode` + `addRootComment` |
| 添加回复 | 输入父评论 ID、内容、作者 | `findCommentInSystem` + `addReply` |
| 显示所有评论 | 前序遍历，按层级缩进显示 | `displayAllComments` / `displayComment` |
| 查找评论 | 根据 ID / 根据作者 | `findCommentById`、`findCommentInSystem`、`findCommentsByAuthor` |
| 删除评论 | 级联删除整棵回复子树 | `deleteCommentFromSystem` / `deleteComment` / `removeFromParent` |
| 点赞评论 | 点赞数 +1 | `likeComment` |
| 统计信息 | 主评论数、总评论数、平均回复数 | `countTotalComments` / `countAllComments` |

后序遍历 `postOrderTraverse`（带 `visit` 函数指针）与 `getTreeDepth` 按教程要求实现，主程序流程与教程一致，未额外调用。

### 与教程阶段对应

| 阶段 | 内容 | 落点 |
|---|---|---|
| 一 | 头文件 + 宏定义（`MAX_CONTENT_LEN`/`MAX_AUTHOR_LEN`/`MAX_DEPTH`/`INIT_CHILDREN_CAPACITY`） | 文件头 |
| 二 | `CommentNode` / `CommentSystem` | 数据结构区 |
| 三 | `createCommentNode`、`addReply`、`initCommentSystem`、`addRootComment` | 树的基本操作区 |
| 四 | `displayComment`（前序）、`postOrderTraverse`（后序）、`displayAllComments` | 遍历区 |
| 五 | `findCommentById`、`findCommentInSystem`、`findCommentsByAuthor` | 查找区 |
| 六 | `removeFromParent`、`deleteComment`、`deleteCommentFromSystem` | 删除区 |
| 七 | `countAllComments`、`countTotalComments`、`getTreeDepth`、`likeComment`、`inputCommentInfo` | 统计与辅助区 |
| 八 | `showMainMenu`、`showSearchMenu` | 菜单区 |
| 九 | `main` 主循环（查找子菜单、退出释放内存） | 文件末尾 |
| 十 | 编译运行与提交命令 | README 与文件尾注释 |

### 编译运行

按教程第十阶段：

```bash
gcc comment_system.c -o comment_system
./comment_system
```

教程的提交命令（仓库根目录执行，本仓库分支为 `main`）：

```bash
git add .
git commit -m "comments"
git push origin main
```

### 与教程原文的差异（均为可编译 / 可运行性修正）

| # | 教程写法 | 本项目 | 原因 |
|---|---|---|---|
| 1 | 先 `createCommentNode` 再 `addReply`，深度超限时节点不释放 | `addReply` 失败时 `free(newReply)` | 第 4 层回复被拒绝时该节点泄漏（ASan 可复现） |
| 2 | 退出释放内存写在 `case 0` 里 | 抽到 `main` 末尾的 `cleanup` 标签，正常退出与输入流结束都会释放 | 脚本输入到 EOF 时也不泄漏 |
| 3 | `scanf` 后直接 `getchar()`，输入非数字会空转 | 判断 `scanf` 返回值，清空本行后重试 | 保证脚本化自测不会卡死 |
| 4 | 查找子菜单没有 `default` 分支 | 增加"无效的选择，请重新输入！" | 输入越界选项时给出提示 |
| 5 | `addRootComment` 成功提示为 `Add repley success！` | 保留原文 | 与教程一致（原文拼写如此） |
| 6 | `postOrderTraverse`、`getTreeDepth` 已实现但主程序未调用 | 保留实现 | 教程附录要求存在，主程序流程与教程一致 |

## 三、测试

```bash
bash tests/smoke_test.sh
```

脚本会用 `-Wall -Wextra` 编译两个程序，喂入脚本化的操作序列，并断言关键输出：

- 音乐播放器：添加 3 首 → 显示 → 排序 → 查询 → 修改（改名，歌手/专辑回车保持）→ 删除 → 加入播放队列 → 显示 → 打乱 → 播放下一首 → 查看历史 → 随机播放 → 退出释放内存，共 12 条断言；
- 评论系统：添加主评论 → 连续回复到第 4 层被拒绝 → 显示全部 → 按 ID 查找 → 按作者查找 → 点赞 → 统计 → 删除整棵回复子树 → 统计，共 12 条断言。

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
├── music-play/
│   └── music_player.c
├── comment-system/
│   └── comment_system.c
└── tests/
    └── smoke_test.sh
```
