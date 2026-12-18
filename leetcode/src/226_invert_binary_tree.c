/*
 * 226. 翻转二叉树
 * 日期：2026-12-18
 * 完成方式：看了答案后很快理解并写出（用户自述）。原始代码原样保留，不在此处修好。
 *
 * 记录见 leetcode/刷题记录.md #009；能力画像见 leetcode/能力画像.md。
 */
#include <assert.h>
#include <stdio.h>

/* 力扣平台预置此定义；本地自测需要真实声明，凯文代码里的同段注释保持原样 */
struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* ================= 凯文提交代码（原样保留） ================= */
/**
* Definition for a binary tree node.
* struct TreeNode {
*     int val;
*     struct TreeNode *left;
*     struct TreeNode *right;
* };
*/
struct TreeNode* invertTree(struct TreeNode* root) {
if (root == NULL) {
return NULL;
}
struct TreeNode* dummy = root->left;
root->left = root->right;
root->right = dummy;
invertTree(root->left);
invertTree(root->right);
return root;
}

/* ================= 以下自测无需修改 ================= */
typedef struct {
    int n;
    int val[8];
    int left[8];   /* 下标，对应 val 数组索引；-1 表示空 */
    int right[8];
    const char *label;
} tc_t;

/* 下标 0 是根 */
static const tc_t CASES[] = {
    {0, {0}, {0}, {0}, "空树"},
    {1, {1}, {-1}, {-1}, "单结点"},
    {2, {1,2}, {1,-1}, {-1,-1}, "根带左孩子"},
    {2, {1,2}, {-1,-1}, {1,-1}, "根带右孩子"},
    {3, {2,1,3}, {1,-1,-1}, {2,-1,-1}, "对称三叉树"},
    {3, {1,2,3}, {1,2,-1}, {-1,-1,-1}, "左链"},
    {3, {1,2,3}, {-1,-1,-1}, {1,2,-1}, "右链"},
    {5, {3,9,20,15,7}, {1,3,-1,-1,-1}, {2,-1,-1,4,-1}, "非线性树"},
    {7, {1,2,3,4,5,6,7}, {1,3,5,6,-1,-1,-1}, {2,4,-1,-1,-1,-1,-1}, "完全二叉树"},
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

/* 翻转后：每个结点 i 的 left 应指向原 right[i]，right 应指向原 left[i] */
static int verify(const tc_t *tc, struct TreeNode *pool, struct TreeNode *ret) {
    if (ret != (tc->n ? &pool[0] : NULL)) return 0;   /* 返回值必须仍是根 */
    for (int i = 0; i < tc->n; ++i) {
        struct TreeNode *want_left  = tc->right[i] >= 0 ? &pool[tc->right[i]] : NULL;
        struct TreeNode *want_right = tc->left[i]  >= 0 ? &pool[tc->left[i]]  : NULL;
        if (pool[i].left != want_left || pool[i].right != want_right) return 0;
    }
    return 1;
}

int main(void) {
    int pass = 0;
    for (int c = 0; c < NCASE; ++c) {
        struct TreeNode pool[8];
        struct TreeNode *root = build_tree(&CASES[c], pool);
        struct TreeNode *ret = invertTree(root);
        int ok = verify(&CASES[c], pool, ret);
        pass += ok;
        printf("  %-14s %s\n", CASES[c].label, ok ? "OK" : "FAIL");
    }
    printf("\n失败用例: %d / %d\n", NCASE - pass, NCASE);
    assert(pass == NCASE);
    puts("226: all tests passed");
    return 0;
}
