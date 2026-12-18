/*
 * LeetCode 21. 合并两个有序链表
 * 记录日期：2026-12-18
 *
 * #006：凯文提交四版，第三版起参考答案后按理解重写，
 * 第三版仍错，第四版改对。原始版本按记录约定不"修好"。
 * 为做回归对照，第一/三版仅函数改名，逻辑原样；
 * 第二版含丢链与可疑改写，放在 #if 0 中只作留档。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/21_merge_two_sorted_lists.c -o 21
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/* ---------------- 第二版：原样保留，不参与运行 ---------------- */
#if 0
struct ListNode* mergeTwoLists(struct ListNode* list1, struct ListNode* list2) {
    if(list1 == NULL) {
        return list2;
    }
    if (list2 == NULL) {
        return list1;
    }
    struct ListNode* p = list1;
    struct ListNode* q = list2;
    while (p->next != NULL) {
        struct ListNode* next1 = p->next;
        struct ListNode* next2 = q->next;
        if (q->val >= p->val && next1->val <= p->val) {
            q->next = NULL;
            list1->next = q;
        }
        p = p->next;
    }
    return list1;
}
#endif
/* 缺陷：next1->val <= p->val 对正常升序链表几乎恒假；q 从不推进，
 * next2 未使用；q->next=NULL 会丢弃剩余 list2，且固定写 list1->next 而非 p->next。 */

/* ---------------- 第一版：仅改名以做回归 ---------------- */
struct ListNode* mergeTwoLists_v1(struct ListNode* list1, struct ListNode* list2) {
    while (list2) {
        struct ListNode* temp = list1;
        struct ListNode* p = NULL;
        while (temp) {
            struct ListNode* next = temp->next;
            if (list2->val >= temp->val) {
                p = list2->next;
                list2->next = next;
                temp->next = list2;
                break;
            }
            temp = next;
        }
        list2 = p;
    }
    return list1;
}
/* 缺陷：找的是第一个 <= 新值的结点，不是最后一个，后续更大的 list2 结点会插到之前插入的结点前面；
 * 若新值小于 list1 头结点或 list1 为空，内层循环不插入，p 保持 NULL，直接丢掉剩余 list2。 */

/* ---------------- 第三版：仅改名以做回归 ---------------- */
struct ListNode* mergeTwoLists_v3(struct ListNode* list1, struct ListNode* list2) {
    struct ListNode dummy;
    dummy.next = NULL;
    struct ListNode* tail = &dummy;
    while (list1 != NULL && list2 != NULL) {
        if (list1->val <= list2->val) {
            tail->next = list1;
            list1 = list1->next;
        }
        else {
            tail->next = list2;
            list2 = list2->next;
        }
        tail = tail->next;
    }
    tail->next = (list1 == NULL) ? list1 : list2;
    return dummy.next;
}
/* 缺陷：循环结束必有一边为 NULL，这个三元表达式两个分支都接到已耗尽的空指针：
 * list1 == NULL 时接 list1，list1 != NULL 时接 list2（此时也为 NULL）。
 * 剩余段永远丢掉；正确写法应接非空的那一侧。 */

/* ---------------- 第四版：最终通过，原样保留 ---------------- */
struct ListNode* mergeTwoLists(struct ListNode* list1, struct ListNode* list2) {
    struct ListNode dummy;
    dummy.next = NULL;
    struct ListNode* tail = &dummy;
    while (list1 != NULL && list2 != NULL) {
        if (list1->val <= list2->val) {
            tail->next = list1;
            list1 = list1->next;
        }
        else {
            tail->next = list2;
            list2 = list2->next;
        }
        tail = tail->next;
    }
    tail->next = (list1 != NULL) ? list1 : list2;
    return dummy.next;
}

/* ---------------- 自测 ---------------- */
typedef struct ListNode *(*fn_t)(struct ListNode *, struct ListNode *);
typedef struct {
    int a[8]; int an; int b[8]; int bn;
    int want[16]; int wn; const char *label;
} tc_t;

static const tc_t CASES[] = {
    {{0},0,{0},0,{0},0, "两表为空"},
    {{0},0,{1,2,3},3,{1,2,3},3, "list1 为空"},
    {{1,2,3},3,{0},0,{1,2,3},3, "list2 为空"},
    {{1,2,4},3,{1,3,4},3,{1,1,2,3,4,4},6, "官方示例"},
    {{1,2},2,{3,4},2,{1,2,3,4},4, "list1 先用尽"},
    {{3,4},2,{1,2},2,{1,2,3,4},4, "list2 先用尽"},
    {{2},1,{1},1,{1,2},2, "各一个，list2 更小"},
    {{1},1,{2},1,{1,2},2, "各一个，list1 更小"},
    {{2},1,{2},1,{2,2},2, "各一个且相等"},
    {{-3,0,5},3,{-2,0,7},3,{-3,-2,0,0,5,7},6, "负数与重复值"},
    {{1,1,1},3,{1,1},2,{1,1,1,1,1},5, "全部相等"},
    {{1,3,5,7},4,{2,4,6,8},4,{1,2,3,4,5,6,7,8},8, "长表交错"},
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

/* 按分配数组逐个回收；合并会改写 next，且错误版本可能成环，不能沿 next 释放 */
static int run(fn_t f, const tc_t *tc) {
    struct ListNode *all[16];
    struct ListNode *a[8] = {NULL}, *b[8] = {NULL};
    struct ListNode *head1 = NULL, *head2 = NULL, *ta = NULL, *tb = NULL;
    int k = 0;
    for (int i = 0; i < tc->an; ++i) {
        a[i] = malloc(sizeof(**a)); assert(a[i]);
        a[i]->val = tc->a[i]; a[i]->next = NULL;
        if (head1) ta->next = a[i]; else head1 = a[i];
        ta = a[i]; all[k++] = a[i];
    }
    for (int i = 0; i < tc->bn; ++i) {
        b[i] = malloc(sizeof(**b)); assert(b[i]);
        b[i]->val = tc->b[i]; b[i]->next = NULL;
        if (head2) tb->next = b[i]; else head2 = b[i];
        tb = b[i]; all[k++] = b[i];
    }
    struct ListNode *got = f(head1, head2);
    int ok = 1;
    for (int i = 0; i < tc->wn && ok; ++i) {
        if (got == NULL || got->val != tc->want[i]) ok = 0;
        else got = got->next;
    }
    if (got != NULL) ok = 0;  /* 还有剩余或成环 */
    for (int i = 0; i < k; ++i) free(all[i]);
    return ok;
}

int main(void) {
    fn_t versions[] = {mergeTwoLists_v1, mergeTwoLists_v3, mergeTwoLists};
    const char *names[] = {"第一版", "第三版", "第四版最终"};
    int pass[3] = {0, 0, 0};
    for (int v = 0; v < 3; ++v) {
        printf("== %s ==\n", names[v]);
        for (int c = 0; c < NCASE; ++c) {
            int ok = run(versions[v], &CASES[c]);
            pass[v] += ok;
            printf("  %-16s %s\n", CASES[c].label, ok ? "OK" : "FAIL");
        }
    }
    printf("\n第一版 %d/%d  第三版 %d/%d  第四版 %d/%d\n",
           pass[0], NCASE, pass[1], NCASE, pass[2], NCASE);
    assert(pass[2] == NCASE);
    assert(pass[0] < NCASE && pass[1] < NCASE);
    puts("21: final version passed");
    return 0;
}
