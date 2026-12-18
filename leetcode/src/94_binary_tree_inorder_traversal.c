/*
 * 94. 二叉树的中序遍历
 * 日期：2026-12-18
 * 完成方式：根据答案理解后自己写出（用户自述）。原始代码原样保留，不在此处修好。
 *
 * 记录见 leetcode/刷题记录.md #007；能力画像见 leetcode/能力画像.md。
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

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
/**
* Note: The returned array must be malloced, assume caller calls free().
*/
void inorder(struct TreeNode* root, int* a, int* returnSize) {
if (root == NULL) {
return;
}
inorder(root->left, a, returnSize);
a[(*returnSize)++] = root->val;
inorder(root->right, a, returnSize);
}
int* inorderTraversal(struct TreeNode* root, int* returnSize) {
int *a = (int*)malloc(sizeof(int) * 100);
*returnSize = 0;
inorder(root, a, returnSize);
return a;
}

/* ================= 以下自测无需修改 ================= */
typedef struct {
    int n;
    int val[8];
    int left[8];
    int right[8];
    int want[8];
    int want_len;
    const char *label;
} tc_t;

/* 下标 0 是根，-1 表示该方向为空 */
static const tc_t CASES[] = {
    {0, {0}, {0}, {0}, {0}, 0, "空树"},
    {1, {1}, {-1}, {-1}, {1}, 1, "单结点"},
    {3, {2,3,1}, {1,2,-1}, {-1,-1,-1}, {1,3,2}, 3, "左链"},
    {3, {1,2,3}, {-1,-1,-1}, {1,2,-1}, {1,2,3}, 3, "右链"},
    {3, {2,1,3}, {1,-1,-1}, {2,-1,-1}, {1,2,3}, 3, "对称三叉树"},
    {5, {3,9,20,15,7}, {1,3,-1,-1,-1}, {2,-1,-1,4,-1}, {15,7,9,3,20}, 5, "非线性树"},
    {4, {1,2,3,4}, {1,-1,-1,-1}, {3,2,-1,-1}, {2,3,1,4}, 4, "左子树带右孩子"},
    {3, {1,2,3}, {-1,2,-1}, {1,-1,-1}, {1,3,2}, 3, "右子树带左孩子"},
    {5, {4,1,5,2,3}, {1,3,-1,-1,-1}, {2,-1,-1,4,-1}, {2,3,1,4,5}, 5, "左右不均"},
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
        int size = -1;
        int *got = inorderTraversal(root, &size);
        int ok = (size == CASES[c].want_len);
        if (ok && CASES[c].want_len > 0) {
            ok = (got != NULL);
            for (int i = 0; ok && i < CASES[c].want_len; ++i)
                ok = (got[i] == CASES[c].want[i]);
        }
        pass += ok;
        printf("  %-18s size=%d (want %d)  %s\n",
               CASES[c].label, size, CASES[c].want_len, ok ? "OK" : "FAIL");
        free(got);
    }
    printf("\n失败用例: %d / %d\n", NCASE - pass, NCASE);
    assert(pass == NCASE);
    puts("94: all tests passed");
    return 0;
}
