/*
 * 当前练习骨架：94. 二叉树的中序遍历
 * 日期：2026-12-18
 *
 * 只填 inorderTraversal 的函数体，其余（题面、核心代码模式签名、8 组边界自测）都已铺好。
 * 填完执行：cd leetcode && make practice
 * 自测全通过即完成，把整个文件发来，我按七项格式追加刷题记录并更新画像。
 *
 * 核心提示：中序遍历是「左子树 -> 根结点 -> 右子树」。
 * 想不出来可以先在纸上画一棵三层树，按这个顺序写出访问序列，再决定代码怎么走。
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/* ================= 题面 =================
 * 给定一个二叉树根节点 root，返回中序遍历结果。
 * 核心代码模式签名（与 OD 机考一致）：
 *   int* inorderTraversal(struct TreeNode* root, int* returnSize)
 * 返回数组需要自行 malloc，并通过 returnSize 告诉平台结果长度。
 */
struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* ===== 核心代码模式签名（与 OD 机考一致），在这里实现 ===== */
int* inorderTraversal(struct TreeNode* root, int* returnSize)
{
    /* TODO:
     * 1. 数结点个数，按个数 malloc 返回数组
     * 2. 按「左 -> 根 -> 右」把结点值填进去
     * 3. 写 *returnSize，返回数组
     * 自测清单：空树、单结点、左链、右链、对称树、非线性树、子树混合、左右不均。 */
    (void)root; (void)returnSize;
    return NULL;   /* 占位：故意让自测失败；填完改成真实返回数组 */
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

static struct TreeNode *build_tree(const tc_t *tc, struct TreeNode *pool)
{
    for (int i = 0; i < tc->n; ++i) {
        pool[i].val = tc->val[i];
        pool[i].left = NULL;
        pool[i].right = NULL;
    }
    for (int i = 0; i < tc->n; ++i) {
        if (tc->left[i] >= 0) pool[i].left = &pool[tc->left[i]];
        if (tc->right[i] >= 0) pool[i].right = &pool[tc->right[i]];
    }
    return tc->n ? &pool[0] : NULL;
}

int main(void)
{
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
    }
    printf("\n失败用例: %d / %d\n", NCASE - pass, NCASE);
    assert(pass == NCASE);
    puts("94: all tests passed");
    return 0;
}
