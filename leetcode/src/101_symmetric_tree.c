/*
 * 101. 对称二叉树
 * 日期：2026-12-18
 * 完成方式：参考答案后两版；第二版漏写 check( 成逗号表达式未过，第三版补对。
 *          原始代码原样保留，不在此处修好。
 *
 * 记录见 leetcode/刷题记录.md #010；能力画像见 leetcode/能力画像.md。
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

/* 力扣平台预置此定义；本地自测需要真实声明，凯文代码里的同段注释保持原样 */
struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* ================= 凯文第二版（未过，原样保留作对照） =================
 * Bug: return check(p->left, q->right) && (p->right, q->left);
 * 第二项漏写 check(，(p->right, q->left) 是逗号表达式，结果为 q->left 指针，
 * 被当 bool 用——右半边根本没有递归比较，只要 q->left 非空就为真。
 */
#if 0
bool check_v2(struct TreeNode* p, struct TreeNode* q) {
if (p == NULL && q == NULL) {
return true;
}
if (p == NULL || q == NULL) {
return false;
}
if (p->val != q->val) {
return false;
}
return check_v2(p->left, q->right) && (p->right, q->left);
}
bool isSymmetric_v2(struct TreeNode* root) {
if (root == NULL) {
return true;
}
return check_v2(root->left,root->right);
}
#endif

/* ================= 凯文最终版（通过，原样保留） ================= */
/**
* Definition for a binary tree node.
* struct TreeNode {
*     int val;
*     struct TreeNode *left;
*     struct TreeNode *right;
* };
*/
bool check(struct TreeNode* p, struct TreeNode* q) {
if (p == NULL && q == NULL) {
return true;
}
if (p == NULL || q == NULL) {
return false;
}
if (p->val != q->val) {
return false;
}
return check(p->left, q->right) && check(p->right, q->left);
}
bool isSymmetric(struct TreeNode* root) {
if (root == NULL) {
return true;
}
return check(root->left,root->right);
}

/* ================= 以下自测无需修改 ================= */
typedef struct {
    int n;
    int val[8];
    int left[8];   /* 下标；-1 表示空 */
    int right[8];
    bool want;
    const char *label;
} tc_t;

static const tc_t CASES[] = {
    {0, {0}, {0}, {0}, true,  "空树"},
    {1, {1}, {-1}, {-1}, true,  "单结点"},
    {3, {1,2,2}, {1,-1,-1}, {2,-1,-1}, true,  "对称三叉树"},
    {3, {1,2,3}, {1,-1,-1}, {2,-1,-1}, false, "左右值不同"},
    {2, {1,2}, {1,-1}, {-1,-1}, false, "只有左孩子"},
    {7, {1,2,2,3,4,4,3}, {1,3,5,-1,-1,-1,-1}, {2,4,6,-1,-1,-1,-1}, true, "完全对称七结点"},
    {5, {1,2,2,3,3}, {1,-1,-1,-1,-1}, {2,3,4,-1,-1}, false, "力扣示例2不对称"},
    {5, {1,2,2,3,3}, {1,-1,4,-1,-1}, {2,3,-1,-1,-1}, true,  "镜像结构对称"},
    {5, {1,2,2,3,3}, {1,3,-1,-1,-1}, {2,-1,4,-1,-1}, true,  "左深右深对称"},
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
        bool got = isSymmetric(root);
        int ok = (got == CASES[c].want);
        pass += ok;
        printf("  %-18s %s (want %s)\n", CASES[c].label,
               got ? "true" : "false", CASES[c].want ? "true" : "false");
        if (!ok) printf("    ^ FAIL\n");
    }
    printf("\n失败用例: %d / %d\n", NCASE - pass, NCASE);
    assert(pass == NCASE);
    puts("101: all tests passed");
    return 0;
}
