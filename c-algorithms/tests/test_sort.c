#include "sort.h"
#include "filter.h"
#include "pid.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static const int expect[] = {1, 2, 3, 5, 7, 9, 11, 13};

int main(void)
{
    int a[] = {9, 3, 7, 1, 13, 5, 11, 2};
    quick_sort(a, 8);
    assert(is_sorted(a, 8));
    for (int i = 0; i < 8; ++i) assert(a[i] == expect[i]);
    assert(binary_search(a, 8, 7) == 4);
    assert(binary_search(a, 8, 8) == -1);

    int b[] = {9, 3, 7, 1, 13, 5, 11, 2};
    heap_sort(b, 8);
    assert(is_sorted(b, 8));

    int32_t m[] = {10, 400, 12, 11, 13};
    assert(median_filter(m, 5) == 12);
    int32_t ov[] = {100, 101, 99, 100};
    assert(oversample_avg(ov, 4) == 100);
    assert(two_point_calib(2048, 0, 4095, 0, 10000) > 4900);

    pid_inc_t pid;
    pid_init(&pid, 120, 10, 5, 0, 1000);
    pid.soft_start_ticks = 20;
    pid.step_limit = 20;
    int32_t out = 0;
    for (int i = 0; i < 200; ++i) out = pid_calc(&pid, 500, 0);
    assert(out == 1000);
    puts("test_sort/filter/pid OK");
    return 0;
}
