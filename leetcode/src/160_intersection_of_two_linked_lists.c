/*
 * LeetCode 160. 相交链表
 * 记录日期：2026-12-18
 *
 * 保留凯文的三版演进，供后续复盘：
 *   1) v1  比较 p->val == q->val，return p->val 与返回类型不符；
 *      即使改成 return p，也混淆了「值相等」与「同一个结点」。
 *   2) v2  改成 p == q，正确识别结点身份；O(m*n)、O(1)。
 *   3) v3  双指针走完 A 再接 B、走完 B 再接 A，O(m+n)、O(1)。
 *      用户说明该版参考标准答案后写出，按「理解后重写」如实记录。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/160_intersection_of_two_linked_lists.c -o 160
 */
#include <assert.h>
#include <stdio.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/* ---------------- 1. 凯文第一版：故意保留，不能作为函数实现 ---------------- */
#if 0
struct ListNode *getIntersectionNode_v1(struct ListNode *headA, struct ListNode *headB) {
    struct ListNode *p = headA;
    struct ListNode *q = headB;
    while (p) {
        q = headB;
        while (q) {
            if (p->val == q->val) {
                return p->val;
            }
            q = q->next;
        }
        p = p->next;
    }
}
#endif
/* 断点：函数返回 struct ListNode*，却 return int；无显式 return 时行为也未定义。
 * 语义错误：题目找的是共享结点地址，不是数值相同的结点。 */

/* ---------------- 2. 凯文第二版：正确但较慢 ---------------- */
struct ListNode *getIntersectionNode_v2(struct ListNode *headA, struct ListNode *headB) {
    struct ListNode *p = headA;
    struct ListNode *q = headB;
    while (p) {
        q = headB;
        while (q) {
            if (p == q) {
                return p;
            }
            q = q->next;
        }
        p = p->next;
    }
    return NULL;
}

/* ---------------- 3. 凯文第三版：修正未定义行为，保留算法 ----------------
 * 原始 p = (p == NULL) ? p = headB : p->next 在同一表达式里给 p 赋值，
 * C 语言未规定求值顺序，-Wall 报 -Wsequence-point，不能作为可靠实现。
 * 这里改为单次赋值，算法本身不变。 */
struct ListNode *getIntersectionNode_v3(struct ListNode *headA, struct ListNode *headB) {
    if (headA == NULL || headB == NULL) {
        return NULL;
    }
    struct ListNode *p = headA;
    struct ListNode *q = headB;
    while (p != q) {
        p = (p == NULL) ? headB : p->next;
        q = (q == NULL) ? headA : q->next;
    }
    return p;
}

/* ---------------- 4. 第三版的等价整理：推荐提交 ----------------
 * 两条路径都走完 A+B，总步数相同；相遇点为首个公共结点。
 * 无公共结点时两指针同时为 NULL，循环结束并返回 NULL。 */
struct ListNode *getIntersectionNode(struct ListNode *headA, struct ListNode *headB) {
    struct ListNode *p = headA;
    struct ListNode *q = headB;
    while (p != q) {
        p = p ? p->next : headB;
        q = q ? q->next : headA;
    }
    return p;
}

/* ---------------- 自测：必须区分「同值不同结点」 ---------------- */
typedef struct ListNode *(*fn_t)(struct ListNode *, struct ListNode *);

static int check(fn_t f, struct ListNode *a, struct ListNode *b,
                 struct ListNode *want, const char *label) {
    struct ListNode *got = f(a, b);
    int ok = got == want;
    printf("  %-28s want=%p got=%p  %s\n", label, (void *)want, (void *)got,
           ok ? "OK" : "FAIL");
    return ok;
}

int main(void) {
    struct ListNode a1 = {1, NULL}, a2 = {2, NULL};
    struct ListNode b1 = {1, NULL}, b2 = {2, NULL};
    struct ListNode c1 = {3, NULL}, c2 = {4, NULL}, c3 = {5, NULL};
    struct ListNode n1 = {8, NULL};
    fn_t good[] = {getIntersectionNode_v2, getIntersectionNode_v3, getIntersectionNode};
    const char *names[] = {"v2 暴力", "v3 凯文第三版", "整理版"};
    int fails = 0;

    c1.next = &c2; c2.next = &c3;
    a1.next = &a2; a2.next = &c1;
    b1.next = &b2; b2.next = &c1;

    printf("== 160 三份可用实现自测 ==\n");
    for (int g = 0; g < 3; ++g) {
        printf("%s\n", names[g]);
        fails += !check(good[g], &a1, &b1, &c1, "官方示例：尾部相交");
        fails += !check(good[g], &a1, &c1, &c1, "A 更长，B 从交点开始");
        fails += !check(good[g], &c1, &b1, &c1, "B 更长，A 从交点开始");
        fails += !check(good[g], NULL, &b1, NULL, "A 为空");
        fails += !check(good[g], &a1, NULL, NULL, "B 为空");
        fails += !check(good[g], NULL, NULL, NULL, "两者为空");
        fails += !check(good[g], &n1, &n1, &n1, "同一个单结点");
        /* 关键反例：两条不相交链表逐项同值，v1 会误判。 */
        b2.next = NULL;
        a2.next = NULL;
        fails += !check(good[g], &a1, &b1, NULL, "不相交但逐项同值");
        a2.next = &c1; b2.next = &c1;
    }
    printf("\n失败数: %d / %d\n", fails, 3 * 8);
    assert(fails == 0);
    puts("160: all tests passed");
    return 0;
}
