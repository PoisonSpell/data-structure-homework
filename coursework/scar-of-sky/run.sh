#!/usr/bin/env bash
# 编译并运行所选题目。用法：
#   bash run.sh          # 依次运行 01、04、05、06、07、08
#   bash run.sh 04       # 只运行第 04 题
#   bash run.sh 01 06 08 # 运行指定的几题
set -e
cd "$(dirname "$0")"

CC=${CC:-gcc}

"$CC" -Wall -Wextra -std=c11 -DSTAIR_TRACE -finstrument-functions \
    check.c \
    linked_list/linked_list.c linked_list/test_linked_list.c \
    tree/tree.c tree/test_tree.c \
    queue/queue.c queue/test_queue.c \
    stack/stack.c stack/test_stack.c \
    sort/sort.c sort/test_sort.c \
    -lm -o check

if [ $# -eq 0 ]; then
    set -- 01 04 05 06 07 08
fi

for id in "$@"; do
    printf '\n===== 第 %s 题 =====\n' "$id"
    ./check "$id"
done
