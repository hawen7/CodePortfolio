/*
 * 108. 将有序数组转换为二叉搜索树
 * 日期：2026-12-18
 * 完成方式：自己先写插入法（首版，残缺且空指针解引用，未通过、未入库）；
 *          参考答案后两版——第二版终止条件写反，第三版改对。
 *          可编译的两版原始代码原样保留，不在此处修好。
 * 记录见 leetcode/刷题记录.md #012；能力画像见 leetcode/能力画像.md。
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/* 力扣平台预置此定义；本地自测需要真实声明 */
struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* ================= 首版（自己的想法，插入法，残缺，未入库） =================
 * 思路错 + 实现错：
 * 1. 有序数组该用「取中点递归建树」得到平衡 BST，不是逐个插入；
 * 2. new = NULL 后直接 new->left->val = val、root = NULL 后 root->left —— 全是空指针解引用；
 * 3. creat 拼写错、循环体没写完，根本编译不过。
 * 此版无法编译，不保留在源码，只在刷题记录里分析。
 */

/* ================= 凯文第二版（参考答案后第一印象，错误，原样保留作对照） =================
 * Bug: if (right > left) return NULL; 终止条件写反了。
 * 应为空区间 right < left 时返回 NULL；写成 > 后：
 * - 单结点 right==left，条件不成立，进入递归 build(0,-1) 等，right<left 继续 ...
 *   实际是 right>left 为假，永不在此返回，一路递归到越界/栈溢出。
 * - 正常有区间时反而立刻返回 NULL。行为完全颠倒。
 */
#if 0
struct TreeNode* build_v2(int* nums, int left, int right) {
if (right > left) {
return NULL;
}
int min = (left + right) / 2;
struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
node->val = nums[min];
node->left = build_v2(nums, left, min - 1);
node->right = build_v2(nums, min + 1, right);
return node;
}
struct TreeNode* sortedArrayToBST_v2(int* nums, int numsSize) {
return build_v2(nums, 0, numsSize - 1);
}
#endif

/* ================= 凯文最终版（改对，原样保留） ================= */
/**
* Definition for a binary tree node.
* struct TreeNode {
*     int val;
*     struct TreeNode *left;
*     struct TreeNode *right;
* };
*/
struct TreeNode* build(int* nums, int left, int right) {
if (right < left) {
return NULL;
}
int min = (left + right) / 2;
struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
node->val = nums[min];
node->left = build(nums, left, min - 1);
node->right = build(nums, min + 1, right);
return node;
}
struct TreeNode* sortedArrayToBST(int* nums, int numsSize) {
return build(nums, 0, numsSize - 1);
}

/* ================= 以下自测无需修改 ================= */
typedef struct {
    int n;
    int a[16];
} tc_t;

static tc_t CASES[] = {
    {0, {0}},
    {1, {1}},
    {2, {1,2}},
    {3, {-10,0,5}},
    {5, {-10,-3,0,5,9}},              /* 力扣示例 */
    {4, {1,2,3,4}},
    {6, {1,2,3,4,5,6}},
    {7, {1,2,3,4,5,6,7}},
    {7, {-7,-3,-1,0,2,5,9}},
    {5, {0,0,1,1,2}},                  /* 含重复值（仍非递减） */
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

static void inorder(struct TreeNode *r, int *out, int *k) {
    if (r == NULL) return;
    inorder(r->left, out, k);
    out[(*k)++] = r->val;
    inorder(r->right, out, k);
}

/* 返回树高；若不平衡返回 -1 */
static int check_balanced(struct TreeNode *r) {
    if (r == NULL) return 0;
    int l = check_balanced(r->left);
    if (l < 0) return -1;
    int rr = check_balanced(r->right);
    if (rr < 0) return -1;
    int diff = l - rr;
    if (diff < 0) diff = -diff;
    if (diff > 1) return -1;
    return (l > rr ? l : rr) + 1;
}

static void free_tree(struct TreeNode *r) {
    if (r == NULL) return;
    free_tree(r->left);
    free_tree(r->right);
    free(r);
}

int main(void) {
    int pass = 0;
    for (int c = 0; c < NCASE; ++c) {
        tc_t *tc = &CASES[c];
        struct TreeNode *root = sortedArrayToBST(tc->a, tc->n);
        int got[16], k = 0;
        inorder(root, got, &k);
        int h = check_balanced(root);
        int inorder_ok = (k == tc->n);
        for (int i = 0; i < k && i < tc->n; ++i) {
            if (got[i] != tc->a[i]) { inorder_ok = 0; break; }
        }
        int ok = inorder_ok && (h >= 0);
        pass += ok;
        printf("  n=%d %-8s inorder=%s balanced=%s height=%d\n", tc->n,
               ok ? "OK" : "FAIL", inorder_ok ? "yes" : "NO",
               h >= 0 ? "yes" : "NO", h);
        if (!ok) {
            printf("    want inorder: ");
            for (int i = 0; i < tc->n; ++i) printf("%d ", tc->a[i]);
            printf("\n    got  inorder: ");
            for (int i = 0; i < k; ++i) printf("%d ", got[i]);
            printf("\n");
        }
        free_tree(root);
    }
    printf("\n通过 %d/%d\n", pass, NCASE);
    assert(pass == NCASE);
    puts("108: all tests passed");
    return 0;
}
