/* 栈 / 单调栈母题（核心代码模式 + C）
 * 1) next_greater: 每个位置右边第一个更大元素的值，无则 -1
 * 2) largest_rectangle: 柱状图最大矩形（哨兵 + 单调栈）
 * 3) final_text_len: 撤销重做类模拟（小写字母追加，'U' 撤销） */
#include "od_util.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

void next_greater(const int *a, int n, int *out)
{
    if (!a || !out) return;
    istack s; istack_init(&s);
    for (int i = 0; i < n; ++i) out[i] = -1;
    for (int i = 0; i < n; ++i) {
        while (!istack_empty(&s) && a[i] > a[istack_top(&s)])
            out[istack_pop(&s)] = a[i];
        istack_push(&s, i);
    }
    istack_free(&s);
}

int largest_rectangle(const int *h, int n)
{
    if (!h || n <= 0) return 0;
    istack s; istack_init(&s);
    long long best = 0;
    for (int i = 0; i <= n; ++i) {
        long long cur = (i == n) ? 0 : h[i];   /* 尾部哨兵 0，强制结算所有柱 */
        while (!istack_empty(&s) && (i == n ? 1 : h[istack_top(&s)] > cur)) {
            long long height = h[istack_pop(&s)];
            int left = istack_empty(&s) ? -1 : istack_top(&s);
            long long area = height * (i - left - 1);
            if (area > best) best = area;
        }
        if (i < n) istack_push(&s, i);
    }
    istack_free(&s);
    return (int)best;
}

int final_text_len(const char *ops)
{
    if (!ops) return 0;
    istack s; istack_init(&s);
    for (const char *p = ops; *p; ++p) {
        if (*p >= 'a' && *p <= 'z') istack_push(&s, *p);
        else if (*p == 'U' && !istack_empty(&s)) istack_pop(&s);
    }
    int n = (int)s.v.len;
    istack_free(&s);
    return n;
}

int main(void)
{
    int a[] = {2, 1, 2, 4, 3};
    int out[5];
    next_greater(a, 5, out);
    assert(out[0] == 4 && out[1] == 2 && out[2] == 4 && out[3] == -1 && out[4] == -1);
    next_greater(NULL, 0, out);

    int h[] = {2, 1, 5, 6, 2, 3};
    assert(largest_rectangle(h, 6) == 10);
    int h2[] = {3, 3, 3};
    assert(largest_rectangle(h2, 3) == 9);
    assert(largest_rectangle(NULL, 0) == 0);

    assert(final_text_len("abcUde") == 4);   /* a b d e */
    assert(final_text_len("UUabc") == 3);
    assert(final_text_len("") == 0);
    printf("stack_monotonic: all tests passed\n");
    return 0;
}
