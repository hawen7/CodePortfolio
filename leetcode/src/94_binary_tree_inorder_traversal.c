/*
 * 94. 二叉树的中序遍历 —— 参考答案（凯文本题未独立做出，2026-12-18）
 *
 * 记录约定：本题凯文没有提交自己的实现，这里保存的是讲解用答案，
 * 与「独立写出 / 参考后重写」的题目区分开，不冒充凯文的代码。
 *
 * 核心：中序 = 左子树 -> 根结点 -> 右子树。
 * 方式一：递归，先数结点再精确 malloc。
 * 方式二：显式栈迭代，避免递归压栈，嵌入式场景更稳妥。
 * 两种方式都填 *returnSize，返回数组由调用方 free。
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* ---------- 方式一：递归（提交用答案） ---------- */
static int count_nodes(struct TreeNode *root) {
    return root == NULL ? 0
        : 1 + count_nodes(root->left) + count_nodes(root->right);
}

static void inorder_rec(struct TreeNode *root, int *res, int *idx) {
    if (root == NULL) return;
    inorder_rec(root->left, res, idx);      /* 左 */
    res[(*idx)++] = root->val;              /* 根 */
    inorder_rec(root->right, res, idx);     /* 右 */
}

int* inorderTraversal(struct TreeNode* root, int* returnSize) {
    int n = count_nodes(root);
    int *res = malloc(sizeof(int) * (n > 0 ? n : 1));
    *returnSize = 0;
    inorder_rec(root, res, returnSize);
    return res;
}

/* ---------- 方式二：显式栈迭代（供对照，不参与提交） ---------- */
typedef struct {
    struct TreeNode **data;
    int top;
    int cap;
} stack_t;

static void push(stack_t *s, struct TreeNode *node) {
    if (s->top == s->cap) {
        s->cap *= 2;
        s->data = realloc(s->data, sizeof(*s->data) * s->cap);
        assert(s->data != NULL);
    }
    s->data[s->top++] = node;
}

static struct TreeNode *pop(stack_t *s) {
    return s->data[--s->top];
}

int* inorderTraversal_iter(struct TreeNode* root, int* returnSize) {
    stack_t s = {NULL, 0, 8};
    s.data = malloc(sizeof(*s.data) * s.cap);
    assert(s.data != NULL);

    int n = count_nodes(root);
    int *res = malloc(sizeof(int) * (n > 0 ? n : 1));
    *returnSize = 0;

    struct TreeNode *cur = root;
    while (cur != NULL || s.top > 0) {
        while (cur != NULL) {
            push(&s, cur);
            cur = cur->left;
        }
        cur = pop(&s);
        res[(*returnSize)++] = cur->val;
        cur = cur->right;
    }
    free(s.data);
    return res;
}

/* ================= 自测（9 组，期望值已用正解验证） ================= */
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
    int pass_rec = 0, pass_iter = 0;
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
        pass_rec += ok;
        free(got);

        size = -1;
        got = inorderTraversal_iter(root, &size);
        int ok2 = (size == CASES[c].want_len);
        if (ok2 && CASES[c].want_len > 0) {
            ok2 = (got != NULL);
            for (int i = 0; ok2 && i < CASES[c].want_len; ++i)
                ok2 = (got[i] == CASES[c].want[i]);
        }
        pass_iter += ok2;
        free(got);

        printf("  %-18s 递归 %s / 迭代 %s\n", CASES[c].label,
               ok ? "OK" : "FAIL", ok2 ? "OK" : "FAIL");
    }
    printf("\n递归 %d/%d，迭代 %d/%d\n", pass_rec, NCASE, pass_iter, NCASE);
    assert(pass_rec == NCASE && pass_iter == NCASE);
    puts("94: all tests passed");
    return 0;
}
