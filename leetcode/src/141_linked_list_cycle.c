/*
 * LeetCode 141. 环形链表
 * 记录日期：2026-12-18
 *
 * #005：凯文一次性直接通过，未参考答案。
 * 下面 hasCycle 是原始提交，原样保留。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/141_linked_list_cycle.c -o 141
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/* ---------------- 凯文原始提交：一次性通过 ---------------- */
bool hasCycle(struct ListNode *head) {
    if (head == NULL || head->next == NULL) {
        return false;
    }
    struct ListNode* slow = head;
    struct ListNode* fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            return true;
        }
    }
    return false;
}

/* ---------------- 自测 ---------------- */
typedef struct {
    int values[8]; int n; int pos; bool want; const char *label;
} tc_t;

/* pos = -1 表示无环；否则尾结点指向下标 pos 的结点 */
static const tc_t CASES[] = {
    {{0},                  0, -1, false, "空链表"},
    {{1},                  1, -1, false, "单结点无环"},
    {{1},                  1,  0, true,  "单结点自环"},
    {{1,2},                2, -1, false, "两结点无环"},
    {{1,2},                2,  0, true,  "两结点回到头"},
    {{1,2,3},              3, -1, false, "三结点无环"},
    {{3,2,0,-4},           4,  1, true,  "官方示例环在下标 1"},
    {{1,2,3,4},            4,  2, true,  "环在中间"},
    {{1,2,3,4},            4,  3, true,  "尾结点自环"},
    {{1,2,3,4,5,6,7,8},   8,  0, true,  "八结点整链成环"},
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

static int run(const tc_t *tc) {
    struct ListNode *nodes[8] = {NULL};
    struct ListNode *head = NULL, *tail = NULL;
    for (int i = 0; i < tc->n; ++i) {
        struct ListNode *node = malloc(sizeof(*node));
        assert(node != NULL);
        nodes[i] = node;
        node->val = tc->values[i];
        node->next = NULL;
        if (head == NULL) head = node;
        else tail->next = node;
        tail = node;
    }
    if (tc->n > 0 && tc->pos >= 0) tail->next = nodes[tc->pos];
    bool got = hasCycle(head);
    for (int i = 0; i < tc->n; ++i) free(nodes[i]);
    return got == tc->want;
}

int main(void) {
    int pass = 0;
    for (int c = 0; c < NCASE; ++c) {
        int ok = run(&CASES[c]);
        pass += ok;
        printf("  %-20s %s\n", CASES[c].label, ok ? "OK" : "FAIL");
    }
    printf("\n141: %d/%d tests passed\n", pass, NCASE);
    assert(pass == NCASE);
    return 0;
}
