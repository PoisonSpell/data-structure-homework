# 轩辕剑 3 · 天之痕 —— 数据结构课业（第 1 次：题 01、04~08）

本目录是《数据结构课程设计》第 1 次课业的答题代码（属于仓库 `data-structure-homework` 的
`coursework/scar-of-sky/`），题目来自
[cjprx/the-scar-of-the-sky-for-data-structure](https://github.com/cjprx/the-scar-of-the-sky-for-data-structure)
（游戏内"课业"第 01~18 题）。

按要求：**题目 1~3 中任选 1 道**（选第 **01** 题：封面选章），**题目 4~8 全部完成**。
本目录只保留了这 6 道题用到的模块（链表、树、队列、栈、排序）和对应的测试，其他模块不在本次作业范围内。

## 完成情况

| 题号 | 题目 | 考点 | 是否完成 | 文件 / 函数 |
|---|---|---|---|---|
| 01 | 封面选章（左右切换章节） | 双向循环链表 | 已完成（1~3 中选做此题） | [`linked_list/linked_list.c`](linked_list/linked_list.c) → `init_cover`、`move_cover` |
| 02 | 初得宝物（行囊加物品） | 带头结点单链表 | 未选做 | `linked_list/linked_list.c` → `bag_add`（返回 -2） |
| 03 | 行囊用药（消耗物品） | 带头结点单链表 | 未选做 | `linked_list/linked_list.c` → `bag_consume`（返回 -2） |
| 04 | 昆仑镜 · 镜纹解封 | 二叉树镜像对称 | 已完成 | [`tree/tree.c`](tree/tree.c) → `is_symmetric` |
| 05 | 如影随形（符鬼足迹） | 循环队列 | 已完成 | [`queue/queue.c`](queue/queue.c) → `enqueue`、`dequeue` |
| 06 | 客栈十二级 | 递归 | 已完成 | [`stack/stack.c`](stack/stack.c) → `stair_ways` |
| 07 | 山路四十级 | 非递归 + 空间 O(1) | 已完成 | [`stack/stack.c`](stack/stack.c) → `stair_ways_fast` |
| 08 | 听天由命（洗牌） | Fisher–Yates | 已完成 | [`sort/sort.c`](sort/sort.c) → `shuffle` |
| 09~18 | 图、查找、存档、炼药、来时路等 | — | 不在本次作业范围 | 仓库中未包含对应模块 |

题号 02、03、10、14、17 的接口仍在头文件里（测试需要），实现统一返回 `-2` 表示未做，不影响本仓库所选题目运行。

## 编译与运行

环境：GCC / C11（Linux、MinGW-w64 均可），不需要额外依赖（只用 `-lm`）。
以下命令都在本目录（`coursework/scar-of-sky/`）下执行，脚本会自动切换到自身所在目录。

```bash
# 一次编译并依次运行 01、04、05、06、07、08
bash run.sh

# 只运行第 04 题（每题都能独立运行）
bash run.sh 04

# 运行多题
bash run.sh 01 06 08
```

脚本实际执行的编译命令：

```bash
gcc -Wall -Wextra -std=c11 -DSTAIR_TRACE -finstrument-functions \
    check.c \
    linked_list/linked_list.c linked_list/test_linked_list.c \
    tree/tree.c tree/test_tree.c \
    queue/queue.c queue/test_queue.c \
    stack/stack.c stack/test_stack.c \
    sort/sort.c sort/test_sort.c \
    -lm -o check
```

也可以手动运行某一题：

```bash
./check 01      # 按题号
./check tree    # 按模块名（tree 模块里 04 的实现，其他题会显示未通过）
```

`-DSTAIR_TRACE -finstrument-functions` 是题目自带的检查：06 必须递归、07 必须非递归，测试会检测调用栈。

## 各题实现要点

- **01 封面选章**：`order` 给出从左到右的章目编号，用 `menu->nodes[order[i]]` 的 `prev/next` 串成双向循环链表（`(i-1+n)%n`、`(i+1)%n`），`current` 指向第一项；单章时左右都指向自身；空菜单时 `current = NULL` 并返回 -1。不分配内存，移动只改 `current`，均 O(1)。
- **04 镜纹解封**：递归判断两棵子树是否镜像——根值相等，且 A 的左与 B 的右、A 的右与 B 的左继续互为镜像；`NULL` 与 `NULL` 匹配，一侧为空另一侧非空即不对称。只读输入，O(n)。
- **05 如影随形**：容量 64 的循环队列，`rear` 指向下一次写入位置；入队前判满、出队前判空，失败时不改队列和输出；下标用 `% CAPACITY` 回绕，出队不清旧槽。
- **06 客栈十二级**：`ways(n) = ways(n-1) + ways(n-2)`，`ways(0)=ways(1)=1`，直接递归实现。
- **07 山路四十级**：滚动两个变量 `prev`、`cur` 迭代计算，O(n) 时间、O(1) 额外空间，不调用递归。
- **08 听天由命**：从 `i = n-1` 到 `1`，`j = rand() % (i+1)`，交换 `arr[i]` 与 `arr[j]`；`n < 2` 时直接返回，保证只调用 `n-1` 次 `rand()`，且函数内不调用 `srand()`。

## 测试结果

`bash run.sh` 的实际输出（节选）：

```
===== 第 01 题 =====
  1/4 从起向左到结，再从结向右回到起
  ...
通过 1 / 1

===== 第 04 题 =====
  1/6 空树和单结点
  ...
通过 1 / 1

===== 第 05 题 =====
  1/5 空队不改输出
  ...
通过 1 / 1

===== 第 06 题 =====
  1/3 原地不动与一级台阶
  ...
通过 1 / 1

===== 第 07 题 =====
  1/4 零级、一级与小规模走法
  ...
通过 1 / 1

===== 第 08 题 =====
  ...
通过 1 / 1
```

## 目录结构

```
.
├── check.c                  # 测试入口（已裁剪为本次作业的 5 个模块）
├── test.h                   # 测试框架宏与结构
├── run.sh                   # 编译 + 按题运行
├── linked_list/             # 题 01（以及未选做的 02、03 接口）
├── tree/                    # 题 04
├── queue/                   # 题 05
├── stack/                   # 题 06、07
└── sort/                    # 题 08
```
