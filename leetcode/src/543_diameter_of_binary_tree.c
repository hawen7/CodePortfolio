/*
 * 543. 二叉树的直径
 * 日期：2026-12-18
 * 完成方式：自己先按「左深度 + 右深度」写第一版（错），参考答案后第二版写对。
 *          两版原始代码原样保留，不在此处修好。
 * 记录见 leetcode/刷题记录.md #011；能力画像见 leetcode/能力画像.md。
 */
#include <assert.h>
#include <stdio.h>

/* 力扣平台预置此定义；本地自测需要真实声明 */
struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* ================= 凯文第一版（自己的想法，错误，原样保留作对照） =================
 * 两个问题：
 * 1. 只算「经过根结点」的直径 depth(left)+depth(right)。
 *    但直径可能落在某个子树内部、根本不经过根——建模不完整，这是主因。
 * 2. depth 三元写反：leftDepth < rightDepth ? leftDepth+1 : rightDepth+1
 *    取了「较小深度 +1」，应取「较大深度 +1」，连经过根的直径都算小了。
 */
int depth_v1(struct TreeNode* root) {
if (root == NULL) {
return 0;
}
int leftDepth = depth_v1(root->left);
int rightDepth = depth_v1(root->right);
return leftDepth < rightDepth ? leftDepth + 1 : rightDepth + 1;
}
int diameterOfBinaryTree_v1(struct TreeNode* root) {
if (root == NULL) {
return 0;
}
return depth_v1(root->left) + depth_v1(root->right);
}

/* ================= 凯文最终版（参考答案后写出，通过，原样保留） ================= */
/**
* Definition for a binary tree node.
* struct TreeNode {
*     int val;
*     struct TreeNode *left;
*     struct TreeNode *right;
* };
*/
int max = 0;
int depth(struct TreeNode* root) {
if (root == NULL) {
return 0;
}
int leftDepth = depth(root->left);
int rightDepth = depth(root->right);
int cur = leftDepth + rightDepth;
if (cur > max) {
max = cur;
}
return leftDepth > rightDepth ? leftDepth + 1 : rightDepth + 1;
}
int diameterOfBinaryTree(struct TreeNode* root) {
if (root == NULL) {
return 0;
}
max = 0;
depth(root);
return max;
}

/* ================= 以下自测无需修改 ================= */
typedef struct {
    int n;
    int val[10];
    int left[10];   /* 下标；-1 表示空 */
    int right[10];
    int want;       /* 直径 = 边数 */
    const char *label;
} tc_t;

static const tc_t CASES[] = {
    {0, {0}, {0}, {0}, 0, "空树"},
    {1, {1}, {-1}, {-1}, 0, "单结点"},
    {2, {1,2}, {1,-1}, {-1,-1}, 1, "两结点左"},
    {3, {1,2,3}, {1,-1,-1}, {-1,2,-1}, 2, "三结点右链"},
    {5, {1,2,3,4,5}, {1,3,-1,-1,-1}, {2,4,-1,-1,-1}, 3, "力扣示例1"},
    {4, {1,2,3,4}, {1,2,3,-1}, {-1,-1,-1,-1}, 3, "左斜链"},
    {4, {1,2,3,4}, {-1,-1,-1,-1}, {1,2,3,-1}, 3, "右斜链"},
    {8, {1,2,4,5,6,7,8,9}, {1,2,4,6,-1,-1,-1,-1}, {-1,3,5,7,-1,-1,-1,-1}, 4, "直径不经过根"},
    {7, {1,2,3,4,5,6,7}, {1,3,5,-1,-1,-1,-1}, {2,4,6,-1,-1,-1,-1}, 4, "完全二叉树"},
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

static struct TreeNode *build_tree(const tc_t *tc, struct TreeNode *pool) {
    for (int i = 0; i < tc->n; ++i) {
        pool[i].val = tc->val[i];
        pool[i].left = NULL;
        pool[i].right = NULL;
    }
    for (int i = 0; i < tc->n; ++i) {
        if (tc->left[i] >= 0)  pool[i].left  = &pool[tc->left[i]];
        if (tc->right[i] >= 0) pool[i].right = &pool[tc->right[i]];
    }
    return tc->n ? &pool[0] : NULL;
}

int main(void) {
    int pass = 0, v1_pass = 0;
    for (int c = 0; c < NCASE; ++c) {
        struct TreeNode pool[10];
        struct TreeNode *root = build_tree(&CASES[c], pool);
        int got  = diameterOfBinaryTree(root);
        int got1 = diameterOfBinaryTree_v1(root);
        int ok = (got == CASES[c].want);
        pass += ok;
        v1_pass += (got1 == CASES[c].want);
        printf("  %-16s 最终版=%d 第一版=%d want=%d%s\n", CASES[c].label,
               got, got1, CASES[c].want, ok ? "" : "  ^ FINAL FAIL");
    }
    printf("\n最终版 %d/%d，第一版 %d/%d\n", pass, NCASE, v1_pass, NCASE);
    assert(pass == NCASE);
    puts("543: final version all tests passed");
    return 0;
}
