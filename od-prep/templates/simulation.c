/* 模拟 / 位运算 / 简单贪心母题（核心代码模式 + C）
 * 1) apply_led_ops: 8 位 LED 控制器，操作串 "on3,off5,t2"
 * 2) non_overlap_count: 按结束时间贪心，最多不重叠区间数
 * 3) gear_weighted_sum: 档位时长统计 */
#include "od_util.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int apply_led_ops(unsigned char *led, const char *ops)
{
    if (!led || !ops) return -1;
    int n = 0, done = 0;
    char **tok = od_split(ops, ",", &n);
    for (int i = 0; i < n; ++i) {
        const char *t = tok[i];
        int bit = -1, mode = 0;
        if (strncmp(t, "on", 2) == 0) { mode = 1; bit = atoi(t + 2); }
        else if (strncmp(t, "off", 3) == 0) { mode = 2; bit = atoi(t + 3); }
        else if (t[0] == 't') { mode = 3; bit = atoi(t + 1); }
        if (mode == 0 || bit < 0 || bit > 7) { od_split_free(tok, n); return -1; }
        unsigned char mask = (unsigned char)(1u << bit);
        if (mode == 1) *led |= mask;
        else if (mode == 2) *led &= (unsigned char)~mask;
        else *led ^= mask;
        ++done;
    }
    od_split_free(tok, n);
    return done;
}

static int cmp_end(const void *a, const void *b)
{
    const int *x = (const int*)a, *y = (const int*)b;
    if (x[1] != y[1]) return (x[1] > y[1]) - (x[1] < y[1]);
    return (x[0] > y[0]) - (x[0] < y[0]);
}

int non_overlap_count(const int *iv, int n)
{
    if (!iv || n <= 0) return 0;
    int (*a)[2] = (int(*)[2])malloc((size_t)n * sizeof(*a));
    for (int i = 0; i < n; ++i) { a[i][0] = iv[2 * i]; a[i][1] = iv[2 * i + 1]; }
    qsort(a, (size_t)n, sizeof(*a), cmp_end);
    int cnt = 0, last_end = -2147483647 - 1;
    for (int i = 0; i < n; ++i)
        if (a[i][0] >= last_end) { ++cnt; last_end = a[i][1]; }
    free(a);
    return cnt;
}

long long gear_weighted_sum(const int *gear, const int *secs, int n)
{
    if (!gear || !secs || n <= 0) return 0;
    long long total = 0;
    for (int i = 0; i < n; ++i) total += (long long)gear[i] * secs[i];  /* 防 int 溢出 */
    return total;
}

int main(void)
{
    unsigned char led = 0;
    assert(apply_led_ops(&led, "on3,on0,t3,off0") == 4);
    assert(led == 0x00);          /* bit3 置位后翻转清零，bit0 置位后 off0 清零 */
    led = 0;
    assert(apply_led_ops(&led, "on8") == -1);
    assert(apply_led_ops(NULL, "on1") == -1);

    int iv[] = {1,3, 2,4, 3,5, 0,6, 5,7};
    assert(non_overlap_count(iv, 5) == 3);   /* 端点相接不算重叠：[1,3][3,5][5,7] */
    assert(non_overlap_count(NULL, 0) == 0);

    int g[] = {1,3,5}, s[] = {10,20,30};
    assert(gear_weighted_sum(g, s, 3) == 10 + 60 + 150);
    assert(gear_weighted_sum(NULL, NULL, 0) == 0);
    printf("simulation: all tests passed\n");
    return 0;
}
