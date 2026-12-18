/*
 * 104. 二叉树的最大深度
 * 日期：2026-12-18
 * 完成方式：看了答案后自己写出（用户自述，一下子写出）。原始代码原样保留，不在此处修好。
 *
 * 记录见 leetcode/刷题记录.md #008；能力画像见 leetcode/能力画像.md。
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
int maxDepth(struct TreeNode* root) {
if (root == NULL) {
return 0;
}
int leftDepth = maxDepth(root->left);
int rightDepth = maxDepth(root->right);
return leftDepth > rightDepth ? leftDepth + 1 : rightDepth + 1;
}

/* ================= 以下自测无需修改 ================= */
typedef struct {
    int n;
    int val[8];
    int left[8];
    int right[8];
    int want;
    const char *label;
} tc_t;

/* 下标 0 是根，-1 表示该方向为空 */
static const tc_t CASES[] = {
    {0, {0}, {0}, {0}, 0, "空树"},
    {1, {1}, {-1}, {-1}, 1, "单结点"},
    {3, {1,2,3}, {1,2,-1}, {-1,-1,-1}, 3, "左链"},
    {3, {1,2,3}, {-1,-1,-1}, {1,2,-1}, 3, "右链"},
    {3, {2,1,3}, {1,-1,-1}, {2,-1,-1}, 2, "对称三叉树"},
    {5, {3,9,20,15,7}, {1,3,-1,-1,-1}, {2,-1,4,-1,-1}, 3, "非线性树"},
    {4, {1,2,3,4}, {1,2,3,-1}, {-1,-1,-1,-1}, 4, "左链四层"},
    {4, {1,2,3,4}, {-1,-1,-1,-1}, {1,2,3,-1}, 4, "右链四层"},
    {5, {1,2,3,4,5}, {1,-1,3,-1,-1}, {2,-1,4,-1,-1}, 3, "左右均衡"},
    {7, {1,2,3,4,5,6,7}, {1,3,-1,-1,-1,-1,-1}, {2,-1,-1,-1,-1,-1,-1}, 3, "左深右浅"},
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
    int pass = 0;
    for (int c = 0; c < NCASE; ++c) {
        struct TreeNode pool[8];
        struct TreeNode *root = build_tree(&CASES[c], pool);
        int got = maxDepth(root);
        int ok = (got == CASES[c].want);
        pass += ok;
        printf("  %-18s depth=%d (want %d)  %s\n",
               CASES[c].label, got, CASES[c].want, ok ? "OK" : "FAIL");
    }
    printf("\n失败用例: %d / %d\n", NCASE - pass, NCASE);
    assert(pass == NCASE);
    puts("104: all tests passed");
    return 0;
}
