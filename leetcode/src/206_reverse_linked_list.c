/*
 * LeetCode 206. 反转链表
 * 记录日期：2026-12-18
 *
 * #003：凯文一次性提交通过，未参考答案。
 * 下面 reverseList 是原始提交，原样保留，不在源文件里"修好"或改名。
 * 变量 dummy 实际充当前驱指针 prev，不影响正确性，仅作命名观察记录。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/206_reverse_linked_list.c -o 206
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/* ---------------- 凯文原始提交：一次性通过 ---------------- */
struct ListNode* reverseList(struct ListNode* head) {
    if (head == NULL) {
        return NULL;
    }
    struct ListNode* p = head;
    struct ListNode* dummy = NULL;
    while(p) {
        struct ListNode* next = p->next;
        p->next = dummy;
        dummy = p;
        p = next;
    }
    return dummy;
}

/* ---------------- 自测 ---------------- */
static struct ListNode *make_list(const int *a, int n) {
    struct ListNode *head = NULL, *tail = NULL;
    for (int i = 0; i < n; ++i) {
        struct ListNode *node = malloc(sizeof(*node));
        assert(node != NULL);
        node->val = a[i];
        node->next = NULL;
        if (head == NULL) head = node;
        else tail->next = node;
        tail = node;
    }
    return head;
}

static int list_eq(const struct ListNode *head, const int *a, int n) {
    int i = 0;
    for (; i < n && head != NULL; ++i, head = head->next) {
        if (head->val != a[i]) return 0;
    }
    return i == n && head == NULL;
}

static void free_list(struct ListNode *head) {
    while (head != NULL) {
        struct ListNode *next = head->next;
        free(head);
        head = next;
    }
}

typedef struct {
    int in[8]; int n; int want[8]; const char *label;
} tc_t;

static const tc_t CASES[] = {
    {{0},           0, {0},                        "空链表"},
    {{7},           1, {7},                        "单结点"},
    {{1,2},         2, {2,1},                      "两个结点"},
    {{1,2,3,4,5},   5, {5,4,3,2,1},               "官方示例"},
    {{-1,0,1},      3, {1,0,-1},                   "含负数与零"},
    {{2,2,3,2},     4, {2,3,2,2},                  "重复值"},
    {{1,2,3,1},     4, {1,3,2,1},                  "首尾同值"},
    {{1,2,3,4,5,6,7,8},8,{8,7,6,5,4,3,2,1},      "八结点"},
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

int main(void) {
    int pass = 0;
    for (int c = 0; c < NCASE; ++c) {
        struct ListNode *head = make_list(CASES[c].in, CASES[c].n);
        head = reverseList(head);
        int ok = list_eq(head, CASES[c].want, CASES[c].n);
        printf("  %-16s %s\n", CASES[c].label, ok ? "OK" : "FAIL");
        pass += ok;
        free_list(head);
    }
    printf("\n206: %d/%d tests passed\n", pass, NCASE);
    assert(pass == NCASE);
    return 0;
}
