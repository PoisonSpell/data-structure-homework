#!/usr/bin/env bash
# 两个课程设计的冒烟测试：编译 + 脚本化操作 + 关键输出断言
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

pass=0

assert_contains() {
    local file="$1"
    local expected="$2"
    if grep -qF -- "$expected" "$file"; then
        pass=$((pass + 1))
        printf '  [PASS] %s\n' "$expected"
    else
        printf '  [FAIL] 期望输出包含：%s\n' "$expected"
        printf '  ---- 实际输出 ----\n'
        cat "$file"
        exit 1
    fi
}

echo "== 编译 =="
gcc -Wall -Wextra -std=c11 "$ROOT/music-play/music_player.c" -o "$TMP/music_player"
gcc -Wall -Wextra -std=c11 "$ROOT/comment-system/comment_system.c" -o "$TMP/comment_system"

echo "== 音乐播放器 =="
printf '%s\n' \
    1 1 晴天 周杰伦 叶惠美 \
    1 夜曲 周杰伦 十一月的萧邦 \
    1 稻香 周杰伦 魔杰座 \
    5 6 4 晴天 3 晴天 "晴天(现场版)" "" "" 2 稻香 5 0 \
    2 1 "晴天(现场版)" 1 夜曲 2 4 2 0 \
    4 3 5 0 \
    | "$TMP/music_player" > "$TMP/music.out"

assert_contains "$TMP/music.out" "歌曲 \"晴天\" 添加成功！"
assert_contains "$TMP/music.out" "========== 歌曲列表 =========="
assert_contains "$TMP/music.out" "歌曲列表已按名称排序！"
assert_contains "$TMP/music.out" "找到歌曲："
assert_contains "$TMP/music.out" "修改成功！"
assert_contains "$TMP/music.out" "歌曲 \"稻香\" 删除成功！"
assert_contains "$TMP/music.out" "歌曲 \"晴天(现场版)\" 已添加到播放队列！"
assert_contains "$TMP/music.out" "播放队列已随机打乱！"
assert_contains "$TMP/music.out" "队列中共有 2 首歌曲"
assert_contains "$TMP/music.out" "正在播放："
assert_contains "$TMP/music.out" "历史记录中共有 1 首歌曲"
assert_contains "$TMP/music.out" "感谢使用，再见！"

echo "== 评论系统 =="
printf '%s\n' \
    1 这个视频太好看了 小明 \
    2 1 确实，已经三刷了 小红 \
    2 2 我也是 小刚 \
    2 3 同感 小美 \
    2 4 还能回复吗 路人 \
    1 借楼问一下 老王 \
    3 \
    4 1 2 0 \
    4 2 小红 0 \
    6 2 \
    7 \
    5 2 \
    7 \
    0 \
    | "$TMP/comment_system" > "$TMP/comments.out"

assert_contains "$TMP/comments.out" "Add repley success！"
assert_contains "$TMP/comments.out" "回复添加成功！"
assert_contains "$TMP/comments.out" "超过最大嵌套深度（3层）！无法添加回复。"
assert_contains "$TMP/comments.out" "========== 评论列表 =========="
assert_contains "$TMP/comments.out" "--- 主评论 1 ---"
assert_contains "$TMP/comments.out" "找到评论："
assert_contains "$TMP/comments.out" "小红 的所有评论："
assert_contains "$TMP/comments.out" "评论 2 点赞成功！当前点赞数：1"
assert_contains "$TMP/comments.out" "主评论数量：2"
assert_contains "$TMP/comments.out" "平均每主评论回复数：1.50"
assert_contains "$TMP/comments.out" "评论 2 及其所有回复已删除！"
assert_contains "$TMP/comments.out" "感谢使用，再见！"

echo
echo "全部通过：$pass 条断言"
