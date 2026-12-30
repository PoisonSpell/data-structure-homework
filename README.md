# 数据结构课程作业（C 语言）

本仓库是数据结构课程的两次课程设计，均为单文件 C 程序，用 gcc 直接编译即可运行。

| 目录 | 内容 | 主要数据结构 | 对应教程 |
|---|---|---|---|
| [`coursework/music-play/`](coursework/music-play/music_player.c) | 简易音乐播放器 | 单链表 + 链式队列 + 链式栈 | 《C版本-音乐播放器实现步骤》 |
| [`coursework/comment-system/`](coursework/comment-system/comment_system.c) | 模拟抖音评论系统 | 多叉树（森林），子节点动态数组 | 《模拟抖音评论系统实现》 |

每个课程设计的功能说明、数据结构设计、实现要点和已知限制，见 [`coursework/README.md`](coursework/README.md)。

作业一的课程设计报告（Word 文档、运行截图、运行记录）在 [`coursework/report/作业一/`](coursework/report/作业一/)。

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
```

Windows + MinGW 控制台为 GBK 时，编译追加 `-fexec-charset=GBK`，否则中文显示为乱码。

## 测试

```bash
bash coursework/tests/smoke_test.sh
```

脚本用 `-Wall -Wextra` 编译两个程序，喂入脚本化操作序列并断言 24 条关键输出；开发过程中另用 `-fsanitize=address,undefined` 验证过无内存错误、无未定义行为、退出无内存泄漏。

## 仓库结构

```
.
└── coursework/
    ├── README.md              # 两份作业的详细说明
    ├── music-play/
    │   └── music_player.c
    ├── comment-system/
    │   └── comment_system.c
    ├── report/
    │   └── 作业一/            # 课程设计报告 docx、运行截图、运行记录
    └── tests/
        └── smoke_test.sh
```
