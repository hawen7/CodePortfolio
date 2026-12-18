#include "od_util.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    /* ivec */
    ivec v; ivec_init(&v);
    for (int i = 0; i < 100; ++i) ivec_push(&v, i * 3);
    assert(v.len == 100 && v.data[99] == 297 && v.cap >= 100);
    qsort(v.data, v.len, sizeof(int), cmp_int_desc);
    assert(v.data[0] == 297);
    ivec_free(&v); assert(v.data == NULL && v.len == 0);

    /* istack */
    istack s; istack_init(&s);
    assert(istack_empty(&s));
    istack_push(&s, 10); istack_push(&s, 20);
    assert(istack_top(&s) == 20 && istack_pop(&s) == 20);
    assert(istack_pop(&s) == 10 && istack_empty(&s));
    istack_free(&s);

    /* iqueue（环形回绕） */
    iqueue q; iqueue_init(&q, 4);
    for (int i = 1; i <= 4; ++i) assert(iqueue_push(&q, i) == 1);
    assert(iqueue_push(&q, 5) == 0);            /* 满 */
    assert(iqueue_pop(&q) == 1);
    assert(iqueue_push(&q, 5) == 1);            /* 回绕后可再入 */
    int order[] = {2, 3, 4, 5};
    for (int i = 0; i < 4; ++i) assert(iqueue_pop(&q) == order[i]);
    assert(iqueue_empty(&q));
    iqueue_free(&q);

    /* imap：负数键、覆盖、冲突 */
    imap m; imap_init(&m);
    imap_put(&m, -7, 70); imap_put(&m, 1024, 1); imap_put(&m, 0, 9);
    imap_put(&m, -7, 71);                       /* 覆盖 */
    int out = 0;
    assert(imap_get(&m, -7, &out) && out == 71);
    assert(imap_get(&m, 1024, &out) && out == 1);
    assert(imap_get(&m, 0, &out) && out == 9);
    assert(!imap_get(&m, 999, &out));
    assert(imap_count(&m) == 3);
    imap_free(&m); assert(imap_count(&m) == 0);

    /* od_split：连续分隔符、首尾分隔符、空串 */
    int n = -1;
    char **a = od_split("  a,,bb, ccc,", " ,", &n);
    assert(n == 3);
    assert(strcmp(a[0], "a") == 0 && strcmp(a[1], "bb") == 0 && strcmp(a[2], "ccc") == 0);
    od_split_free(a, n);
    a = od_split("", ",", &n); assert(n == 0 && a == NULL);
    a = od_split(",,,", ",", &n); assert(n == 0);

    printf("od_util: all tests passed\n");
    return 0;
}
