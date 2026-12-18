/*
 * LeetCode 234. 回文链表
 * 记录日期：2026-12-18
 *
 * #004：凯文提交五版，从第三版开始参考标准答案后按理解重写，
 * 第五版最终通过。原始版本放在 #if 0 中，不在源文件里"修好"。
 * reverseList 与 #003 的辅助函数相同，这里只保留一份供第四/五版复用。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/234_palindrome_linked_list.c -o 234
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/* ---------------- 第一版：原样保留，存在无限循环 ---------------- */
#if 0
bool isPalindrome(struct ListNode* head) {
    struct ListNode* p = head;
    struct ListNode* q = head;
    int len = 0;
    while(p) {
        len++;
        p = p->next;
    }
    while (len / 2) {
        q = head;
        while (len - 1) {
            q = q -> next;
        }
        if (p != q) {
            return false;
        }
    }
    return true;
}
#endif
/* 缺陷：len 在循环内从不变化，len/2 与 len-1 都是固定条件；
 * q 会一路走到 NULL 后继续解引用。p 第一次遍历后已是 NULL。 */

/* ---------------- 第二版：原样保留，存在空指针解引用 ---------------- */
#if 0
bool isPalindrome(struct ListNode* head) {
    struct ListNode* p = head;
    struct ListNode* q = head;
    int len = 0;
    while(p) {
        len++;
        p = p->next;
    }
    p = head;
    int cur = len;
    while (len / 2) {
        q = head;
        while (cur--) {
            q = q -> next;
        }
        if (p->val != q->val) {
            return false;
        }
        len--;
        p = p->next;
    }
    return true;
}
#endif
/* 缺陷：从 head 走 len 步到的是 NULL，不是尾结点；cur 变成 -1 后
 * while(cur--) 仍为真，且每轮没有重置。第一轮就会 q->val 崩溃。 */

/* ---------------- 第三版：原样保留，快慢指针条件错误 ---------------- */
#if 0
struct ListNode *reverseList(struct ListNode* head) {
    if (head == NULL) {
        return NULL;
    }
    struct ListNode* p = head;
    struct ListNode* dummy = NULL;
    while (p) {
        struct ListNode* next = p->next;
        p->next = dummy;
        dummy = p;
        p = next;
    }
    return dummy;
}
bool isPalindrome(struct ListNode* head) {
    if (head == NULL || head->next == NULL) {
        return true;
    }
    struct ListNode* p = head;
    struct ListNode* q = head;
    while (q->next == NULL) {
        p = p->next;
        q = q->next->next;
    }
    struct ListNode* newList = reverseList(p);
    while (head) {
        if (newList->val != head->val) {
            return false;
        }
        head = head->next;
        newList = newList->next;
    }
    return true;
}
#endif
/* 缺陷：q->next == NULL 只在 q 已到尾结点时成立，长度 >1 时循环直接不执行；
 * 若真进入循环，q->next->next 会解引用 NULL。
 * 于是 p 一直等于 head，反转的是整条链表；原 head 变成尾结点，
 * while(head) 往往只比较一次就结束。 */

/* ---------------- 共用辅助函数：与 #003 相同 ---------------- */
struct ListNode *reverseList(struct ListNode* head) {
    if (head == NULL) {
        return NULL;
    }
    struct ListNode* p = head;
    struct ListNode* dummy = NULL;
    while (p) {
        struct ListNode* next = p->next;
        p->next = dummy;
        dummy = p;
        p = next;
    }
    return dummy;
}

/* ---------------- 第四版：仅函数改名以同时做回归对照 ----------------
 * 与原始第四版唯一差异是 isPalindrome -> isPalindrome_v4。
 * 快慢指针已修对，但比较循环仍漏掉偶数长度的最后一轮。 */
bool isPalindrome_v4(struct ListNode* head) {
    if (head == NULL || head->next == NULL) {
        return true;
    }
    struct ListNode* p = head;
    struct ListNode* q = head;
    while (q != NULL && q->next != NULL) {
        p = p->next;
        q = q->next->next;
    }
    struct ListNode* newList = reverseList(p);
    while (newList->next != NULL) {
        if (newList->val != head->val) {
            return false;
        }
        head = head->next;
        newList = newList->next;
    }
    return true;
}

/* ---------------- 第五版：最终通过，原样保留 ---------------- */
bool isPalindrome(struct ListNode* head) {
    if (head == NULL || head->next == NULL) {
        return true;
    }
    struct ListNode* p = head;
    struct ListNode* q = head;
    while (q != NULL && q->next != NULL) {
        p = p->next;
        q = q->next->next;
    }
    struct ListNode* newList = reverseList(p);
    while (newList != NULL) {
        if (newList->val != head->val) {
            return false;
        }
        head = head->next;
        newList = newList->next;
    }
    return true;
}

/* ---------------- 自测 ---------------- */
/* 反转会把链表拆成两条共享尾段的链，不能沿 next 释放；按分配数组逐个回收 */
static struct ListNode *make_list(const int *a, int n, struct ListNode **nodes) {
    struct ListNode *head = NULL, *tail = NULL;
    for (int i = 0; i < n; ++i) {
        struct ListNode *node = malloc(sizeof(*node));
        assert(node != NULL);
        nodes[i] = node;
        node->val = a[i];
        node->next = NULL;
        if (head == NULL) head = node;
        else tail->next = node;
        tail = node;
    }
    return head;
}

typedef bool (*fn_t)(struct ListNode *);
typedef struct { int in[8]; int n; bool want; const char *label; } tc_t;

static const tc_t CASES[] = {
    {{0},               0, true,  "空链表"},
    {{7},               1, true,  "单结点"},
    {{1,1},             2, true,  "两结点回文"},
    {{1,2},             2, false, "两结点非回文"},
    {{1,2,1},           3, true,  "奇数回文"},
    {{1,2,3},           3, false, "奇数非回文"},
    {{1,2,2,1},         4, true,  "官方示例"},
    {{1,2,3,1},         4, false, "偶数非回文"},
    {{1,2,3,2,1},       5, true,  "五结点回文"},
    {{1,2,3,3,2,1},     6, true,  "六结点回文"},
    {{1,2,3,4,2,1},     6, false, "六结点非回文"},
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

static int run(fn_t f, const tc_t *tc) {
    struct ListNode *nodes[8] = {NULL};
    struct ListNode *head = make_list(tc->in, tc->n, nodes);
    bool got = f(head);
    for (int i = 0; i < tc->n; ++i) free(nodes[i]);
    return got == tc->want;
}

int main(void) {
    int pass5 = 0, pass4 = 0;
    printf("== 第五版 ==\n");
    for (int c = 0; c < NCASE; ++c) {
        int ok = run(isPalindrome, &CASES[c]);
        pass5 += ok;
        printf("  %-16s %s\n", CASES[c].label, ok ? "OK" : "FAIL");
    }
    printf("\n== 第四版回归对照（预期偶数非回文漏检）==\n");
    for (int c = 0; c < NCASE; ++c) {
        int ok = run(isPalindrome_v4, &CASES[c]);
        pass4 += ok;
        printf("  %-16s %s\n", CASES[c].label, ok ? "OK" : "FAIL");
    }
    printf("\n第五版: %d/%d  第四版: %d/%d\n", pass5, NCASE, pass4, NCASE);
    assert(pass5 == NCASE);
    assert(pass4 < NCASE);
    puts("234: final version passed");
    return 0;
}
