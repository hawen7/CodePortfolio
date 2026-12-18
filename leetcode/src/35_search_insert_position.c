/*
 * 35. 搜索插入位置
 * 日期：2026-12-18
 * 完成方式：自己先写线性扫描版（第一版，插入点算错，未通过）；
 *          参考答案后一次写出二分版（正确）。
 *          两版原始代码原样保留，不在此处修好。
 * 记录见 leetcode/刷题记录.md #013；能力画像见 leetcode/能力画像.md。
 */
#include <assert.h>
#include <stdio.h>

/* ================= 凯文第一版（自己写，错误，改名作回归对照） =================
 * Bug（边界 off-by-one + 没用有序性）：
 * 1. 第二循环找到 nums[i+1] > target 时返回 i，而不是 i+1 —— 插入点少算 1；
 *    例如 [1,3,5,6] target=2 返回 0，正确应为 1。
 * 2. target 大于所有元素时第二循环不触发，落到 return 0，正确应返回 numsSize；
 *    例如 [1,3,5,6] target=7 返回 0，正确应为 4。
 * 3. 循环条件 i < numsSize-1 使最后一个元素永不参与比较。
 * 4. 线性扫描 O(n)，没用题目"升序"条件做二分。
 * target 存在时第一循环直接返回下标，这部分是对的；只有"插入"场景全错。
 */
int searchInsert_v1(int* nums, int numsSize, int target) {
for (int i = 0; i < numsSize; i++) {
if (nums[i] == target) {
return i;
}
}
for (int i = 0; i < numsSize - 1; i++) {
if (nums[i + 1] > target) {
return i;
}
}
return 0;
}

/* ================= 凯文第二版（参考答案后写出，正确，原样保留） ================= */
/**
* Given a sorted array of distinct integers and a target, return the index
* if found, or the index where it would be inserted in order (O(log n)).
*/
int searchInsert(int* nums, int numsSize, int target) {
int left = 0;
int right = numsSize - 1;
while (left <= right) {
int mid = (left + right) / 2;
if (nums[mid] == target) {
return mid;
} else if (nums[mid] > target) {
right = mid - 1;
} else {
left = mid + 1;
}
}
return left;
}

/* ================= 以下自测无需修改 ================= */
typedef struct {
    int n;
    int a[8];
    int target;
    int want;
} tc_t;

static tc_t CASES[] = {
    {4, {1,3,5,6}, 5, 2},         /* 存在，中间 */
    {4, {1,3,5,6}, 2, 1},         /* 插入中间 */
    {4, {1,3,5,6}, 7, 4},         /* 插末尾 */
    {4, {1,3,5,6}, 0, 0},         /* 插开头 */
    {4, {1,3,5,6}, 1, 0},         /* 存在，第一个 */
    {4, {1,3,5,6}, 6, 3},         /* 存在，最后 */
    {4, {1,3,5,6}, 3, 1},         /* 存在，中间 */
    {1, {1}, 0, 0},               /* 单元素，插前 */
    {1, {1}, 1, 0},               /* 单元素，存在 */
    {1, {1}, 2, 1},               /* 单元素，插后 */
    {3, {1,3,5}, 4, 2},           /* 插入靠后 */
    {6, {2,4,6,8,10,12}, 9, 4},   /* 较长数组插入 */
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

int main(void) {
    int pass = 0, pass_v1 = 0;
    for (int c = 0; c < NCASE; ++c) {
        tc_t *tc = &CASES[c];
        int got = searchInsert(tc->a, tc->n, tc->target);
        int got_v1 = searchInsert_v1(tc->a, tc->n, tc->target);
        int ok = (got == tc->want);
        pass += ok;
        pass_v1 += (got_v1 == tc->want);
        printf("  n=%d target=%d want=%d  v2=%d %-4s  v1=%d %s\n",
               tc->n, tc->target, tc->want, got, ok ? "OK" : "FAIL",
               got_v1, got_v1 == tc->want ? "OK" : "FAIL");
    }
    printf("\n正确版通过 %d/%d；第一版(原始)通过 %d/%d\n",
           pass, NCASE, pass_v1, NCASE);
    assert(pass == NCASE);
    puts("35: all tests passed");
    return 0;
}
