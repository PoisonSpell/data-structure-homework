#include "tree.h"

/* 04 昆仑镜 · 镜纹解封。可在这里添加 static 辅助函数。 */

/* 判断两棵子树是否互为镜像：根值相同，且 a 的左与 b 的右、a 的右与 b 的左分别镜像 */
static bool mirror(TreeNode *a, TreeNode *b) {
    if (a == NULL || b == NULL) {
        return a == b;          /* 两边都空才算匹配 */
    }
    if (a->value != b->value) {
        return false;
    }
    return mirror(a->left, b->right) && mirror(a->right, b->left);
}

bool is_symmetric(TreeNode *root) {
    if (root == NULL) {
        return true;            /* 空树对称 */
    }
    return mirror(root->left, root->right);
}

/* 17 神农鼎 · 照方炼药。内部数据结构与算法由你设计。 */
int make_plan(const Recipe recipes[], int recipe_count,
              const Item inventory[], int item_count,
              int target, int quantity, CraftPlan *plan) {
    (void)recipes; (void)recipe_count; (void)inventory; (void)item_count;
    (void)target; (void)quantity; (void)plan;
    return -2;
}

/* 17 · 批量炼制（必做） */
int max_batch(const Recipe recipes[], int recipe_count,
              const Item inventory[], int item_count, int target, int limit) {
    (void)recipes; (void)recipe_count; (void)inventory; (void)item_count;
    (void)target; (void)limit;
    return -2;
}

/* 17 · 自动配药（选做） */
int auto_plan(const Formula recipes[], int recipe_count,
              const Item inventory[], int item_count, int target, int out[AUTO_STEPS]) {
    (void)recipes; (void)recipe_count; (void)inventory; (void)item_count;
    (void)target; (void)out;
    return -2;
}
