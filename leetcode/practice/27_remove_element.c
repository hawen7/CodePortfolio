/*
 * ★ 下一题练习骨架：27. 移除元素（leetcode/题单.md 阶段 0）
 * 日期：2026-12-18  对应 #001（283 移动零）的同构题
 *
 * 只填 remove_element 的函数体，其余（题面、核心代码模式签名、8 组边界自测）都已铺好。
 * 填完执行：cd leetcode && make practice
 * 自测全通过即完成，把整个文件发来，我按七项格式记 #002 并更新水平画像。
 *
 * 想不出来再读 od-prep/templates/two_pointers.c 的 remove_element 与文件头注释。
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ================= 题面 =================
 * 给你一个数组 nums 和一个值 val，你需要 原地 移除所有数值等于 val 的元素，
 * 并返回移除后数组的新长度。
 * 不要使用额外的数组空间，必须仅使用 O(1) 额外空间并 原地修改 输入数组。
 * 元素的顺序可以改变。你不需要考虑数组中超出新长度后面的元素。
 *
 * 说明（为什么顺序可变）：判题只检查新长度和前 k 个元素，
 * 前 k 个元素只需包含所有不等于 val 的元素，顺序不限。
 * 所以自测用「多重集合相等」判定，不要求保持原顺序。
 */

/* ===== 核心代码模式签名（与 OD 机考一致），在这里实现 ===== */
int remove_element(int *nums, int numsSize, int val)
{
    /* TODO: 先独立想 15 分钟，再动手。
     * 自查清单（从 283 提炼）：连续待删值、空数组、单元素、全待删、无待删。
     * 关键一问：删除/前移之后，扫描指针要不要回退？ */
    (void)nums; (void)numsSize; (void)val;
    return -1;   /* 占位：故意让自测失败；填完改成真实新长度 */
}

/* ================= 以下自测无需修改 ================= */
static int cmp_int(const void *a, const void *b)
{
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);   /* 避免 x-y 溢出 */
}

/* 允许任意顺序：排序后比较前 k 个元素与期望集合 */
static int same_multiset(const int *a, const int *b, int n)
{
    int x[16], y[16];
    if (n < 0 || n > 16) return 0;   /* 也让 -O2 的内联分析明确 n 的范围 */
    memcpy(x, a, (size_t)n * sizeof(int));
    memcpy(y, b, (size_t)n * sizeof(int));
    qsort(x, (size_t)n, sizeof(int), cmp_int);
    qsort(y, (size_t)n, sizeof(int), cmp_int);
    return memcmp(x, y, (size_t)n * sizeof(int)) == 0;
}

typedef struct {
    int in[16]; int n; int val; int want_len; int want[16]; const char *label;
} tc_t;

static const tc_t CASES[] = {
    {{3,2,2,3},             4, 3, 2, {2,2},           "官方示例 1"},
    {{0,1,2,2,3,0,4,2},    8, 2, 5, {0,1,3,0,4},    "官方示例 2"},
    {{2,2,2,1},             4, 2, 1, {1},             "连续待删值在开头"},
    {{1,2,3},               3, 9, 3, {1,2,3},         "无待删值"},
    {{7,7,7},               3, 7, 0, {0},             "全部待删"},
    {{5},                   1, 5, 0, {0},             "单元素命中"},
    {{5},                   1, 3, 1, {5},             "单元素不命中"},
    {{0},                   0, 1, 0, {0},             "空数组"},
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

int main(void)
{
    int buf[16], fail = 0;
    for (int c = 0; c < NCASE; ++c) {
        memcpy(buf, CASES[c].in, (size_t)CASES[c].n * sizeof(int));
        int got = remove_element(buf, CASES[c].n, CASES[c].val);
        /* got == want_len 时 got 必在 0..8，可安全用作比较长度 */
        int ok = (got == CASES[c].want_len) &&
                 same_multiset(buf, CASES[c].want, got);
        if (!ok) ++fail;
        printf("  %-20s len=%d (want %d)  %s\n",
               CASES[c].label, got, CASES[c].want_len, ok ? "OK" : "FAIL");
    }
    printf("\n失败用例: %d / %d\n", fail, NCASE);
    assert(fail == 0);
    printf("27: all tests passed\n");
    return 0;
}
