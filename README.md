# 数据结构课程作业（C 语言）

本仓库是同一门数据结构课程的三次作业：两次课程设计（音乐播放器、评论系统）为单文件 C 程序，
第三次是《轩辕剑 3 · 天之痕》数据结构课业（题 01、04~08），按题目提供的测试框架提交。

| 目录 | 内容 | 主要数据结构 | 对应教程 |
|---|---|---|---|
| [`coursework/music-play/`](coursework/music-play/music_player.c) | 简易音乐播放器 | 单链表 + 链式队列 + 链式栈 | 《C版本-音乐播放器实现步骤》 |
| [`coursework/comment-system/`](coursework/comment-system/comment_system.c) | 模拟抖音评论系统 | 多叉树（森林），子节点动态数组 | 《模拟抖音评论系统实现》 |
| [`coursework/scar-of-sky/`](coursework/scar-of-sky/) | 天之痕课业：题 01 封面选章、04 镜纹解封、05 符鬼足迹、06 客栈十二级、07 山路四十级、08 听天由命 | 双向循环链表、二叉树、循环队列、递归/迭代、Fisher–Yates | 游戏内"课业"第 01~08 题 |

前两次课程设计的功能说明、数据结构设计、实现要点和已知限制，见 [`coursework/README.md`](coursework/README.md)；
天之痕课业的题目对照、实现要点与运行方式，见 [`coursework/scar-of-sky/README.md`](coursework/scar-of-sky/README.md)。

## 编译与运行

```bash
# 课程设计 1：音乐播放器
cd coursework/music-play
gcc -Wall -Wextra music_player.c -o music_player
./music_player

# 课程设计 2：评论系统
cd coursework/comment-system
gcc -Wall -Wextra comment_system.c -o comment_system
./comment_system

# 第三次作业：天之痕课业（题 01、04~08），脚本负责编译与按题运行
cd coursework/scar-of-sky
bash run.sh          # 依次运行 01、04、05、06、07、08
bash run.sh 04       # 只运行第 04 题
```

Windows + MinGW 控制台为 GBK 时，编译追加 `-fexec-charset=GBK`，否则中文显示为乱码。

## 测试

```bash
bash coursework/tests/smoke_test.sh
```

脚本用 `-Wall -Wextra` 编译两个程序，喂入脚本化操作序列并断言 24 条关键输出；开发过程中另用 `-fsanitize=address,undefined` 验证过无内存错误、无未定义行为、退出无内存泄漏。

天之痕课业用题目自带的测试框架逐题运行：

```bash
bash coursework/scar-of-sky/run.sh
```

## 仓库结构

```
.
└── coursework/
    ├── README.md              # 两次课程设计的详细说明
    ├── music-play/
    │   └── music_player.c
    ├── comment-system/
    │   └── comment_system.c
    ├── scar-of-sky/           # 天之痕课业：题 01、04~08
    │   ├── README.md
    │   ├── run.sh             # 编译 + 按题运行
    │   ├── check.c
    │   ├── test.h
    │   ├── linked_list/       # 01（以及未选做的 02、03 接口）
    │   ├── tree/              # 04
    │   ├── queue/             # 05
    │   ├── stack/             # 06、07
    │   └── sort/              # 08
    └── tests/
        └── smoke_test.sh
```
