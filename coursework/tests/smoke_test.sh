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
    if grep -qF "$expected" "$file"; then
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
gcc -Wall -Wextra -std=c11 "$ROOT/music-player/music_player.c" -o "$TMP/music_player"
gcc -Wall -Wextra -std=c11 "$ROOT/comment-system/comment_system.c" -o "$TMP/comment_system"

echo "== 音乐播放器 =="
printf '%s\n' \
    1 1 晴天 周杰伦 叶惠美 \
    1 夜曲 周杰伦 十一月的萧邦 \
    1 稻香 周杰伦 魔杰座 \
    5 6 7 晴天 7 夜曲 7 晴天 0 \
    2 3 4 2 0 \
    3 1 2 3 1 0 \
    4 5 0 \
    | "$TMP/music_player" > "$TMP/music.out"

assert_contains "$TMP/music.out" "已添加《晴天》"
assert_contains "$TMP/music.out" "歌曲库（共 3 首）"
assert_contains "$TMP/music.out" "已按歌名排序"
assert_contains "$TMP/music.out" "《夜曲》已加入播放队列"
assert_contains "$TMP/music.out" "播放队列已重新打乱"
assert_contains "$TMP/music.out" "♪ 正在播放：晴天 - 周杰伦"
assert_contains "$TMP/music.out" "播放历史（最新在最上面，共 1 首）"
assert_contains "$TMP/music.out" "最近播放的是："
assert_contains "$TMP/music.out" "已撤销最近一条播放记录"
assert_contains "$TMP/music.out" "已释放全部内存，再见"

echo "== 评论系统 =="
printf '%s\n' \
    1 小明 这个视频太好看了 \
    2 1 小红 确实，已经三刷了 \
    2 2 小刚 我也是 \
    2 3 小美 同感 \
    2 4 路人 还能回复吗 \
    1 老王 借楼问一下 \
    4 2 3 5 2 6 小红 9 8 \
    7 2 8 0 \
    | "$TMP/comment_system" > "$TMP/comments.out"

assert_contains "$TMP/comments.out" "主评论发布成功，编号 #1"
assert_contains "$TMP/comments.out" "回复成功，编号 #2"
assert_contains "$TMP/comments.out" "已到达最大嵌套深度（3 层回复），不能再回复 #4"
assert_contains "$TMP/comments.out" "已为 #2 小红 的评论点赞，当前赞数：1"
assert_contains "$TMP/comments.out" "全部评论（共 5 条，其中主评论 2 条、回复 3 条）"
assert_contains "$TMP/comments.out" "作者「小红」的评论"
assert_contains "$TMP/comments.out" "后序遍历（先子后父）"
assert_contains "$TMP/comments.out" "最大嵌套深度：3 层"
assert_contains "$TMP/comments.out" "已删除 #2 及其回复，共 3 条"
assert_contains "$TMP/comments.out" "已释放全部内存，再见"

echo
echo "全部通过：$pass 条断言"
