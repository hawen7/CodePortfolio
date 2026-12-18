/*
 * 121. 买卖股票的最佳时机
 * 日期：2026-12-18
 * 完成方式：自己先写"全局最低价 -> 之后最高价"版（第一版，漏掉先买后卖的时序约束）；
 *          参考答案后一次写出"历史最低价 + 最大利润"一次遍历版（正确）。
 *          两版原始代码原样保留，第一版改名参与回归对照，不在此处修好。
 * 记录见 leetcode/刷题记录.md #015；能力画像见 leetcode/能力画像.md。
 */
#include <assert.h>
#include <stdio.h>

/* ================= 凯文第一版（自己写，错误，改名作回归对照） =================
 * 思路：先找全局最低价及其下标 cur，再从 cur 向后找最高价，返回最高-最低。
 * Bug（问题建模）：全局最低价不一定在全局最高价之前，交易要求先买后卖。
 * 当最优利润来自"较早的低点 + 之后的高点"、而全局最低价出现在该高点之后时，
 * 第一版会漏掉这个更优组合。
 * 反例：
 *   [2,4,1]    第一版 min=1@idx2，后面 max=1，返回 0；正确应 idx0 买2、idx1 卖4，利润 2。
 *   [1,5,0,3]  第一版 min=0@idx2，后面 max=3，返回 3；正确应 idx0 买1、idx1 卖5，利润 4。
 *   [3,2,6,5,0,3] 第一版 min=0@idx4，后面 max=3，返回 3；正确应 idx1 买2、idx2 卖6，利润 4。
 * 官方样例恰好抓不到这个 bug——又是"样例过了不等于正确"。
 */
int maxProfit_v1(int* prices, int pricesSize) {
int min = prices[0];
int cur = 0;
int max = 0;
for (int i = 1; i < pricesSize; i++) {
if (prices[i] < min) {
min = prices[i];
cur = i;
}
}
for (int i = cur; i < pricesSize; i++) {
if (prices[i] > max) {
max = prices[i];
}
}
return max - min;
}

/* ================= 凯文最终版（参考答案后写出，正确，原样保留） ================= */
int maxProfit(int* prices, int pricesSize) {
if (pricesSize < 1) {
return 0;
}
int min = prices[0];
int max = 0;
for (int i = 1; i < pricesSize; i++) {
int temp = prices[i] - min;
if (temp > max) {
max = temp;
}
if (prices[i] < min) {
min = prices[i];
}
}
return max;
}

/* ================= 以下自测无需修改 ================= */
typedef struct {
    int n;
    int a[10];
    int want;
} tc_t;

static tc_t CASES[] = {
    {6, {7,1,5,3,6,4}, 5},       /* 力扣示例1：idx1买1，idx4卖6 */
    {5, {7,6,4,3,1}, 0},         /* 力扣示例2：递减，无利润 */
    {3, {2,4,1}, 2},             /* 时序反例①：最优在全局最低价之前 */
    {4, {1,5,0,3}, 4},           /* 时序反例②：最优在全局最低价之前 */
    {5, {2,1,2,0,4}, 4},         /* 全局最低价之后有最高价，第一版也能对 */
    {8, {3,3,5,0,0,3,1,4}, 4},   /* 全局最低价之后有最高价，第一版也能对 */
    {1, {1}, 0},                 /* 单元素 */
    {2, {1,2}, 1},
    {2, {2,1}, 0},
    {5, {1,2,3,4,5}, 4},         /* 递增 */
    {5, {5,4,3,2,1}, 0},         /* 递减 */
    {4, {2,2,2,2}, 0},           /* 持平 */
    {4, {0,0,0,1}, 1},           /* 价格可为 0 */
    {6, {3,2,6,5,0,3}, 4},       /* 时序反例③：最优在全局最低价之前 */
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

int main(void) {
    int pass = 0, pass_v1 = 0;
    for (int c = 0; c < NCASE; ++c) {
        tc_t *tc = &CASES[c];
        int got = maxProfit(tc->a, tc->n);
        int got_v1 = maxProfit_v1(tc->a, tc->n);
        int ok = (got == tc->want);
        pass += ok;
        pass_v1 += (got_v1 == tc->want);
        printf("  n=%d want=%d  v2=%d %-4s  v1=%d %s\n",
               tc->n, tc->want, got, ok ? "OK" : "FAIL",
               got_v1, got_v1 == tc->want ? "OK" : "FAIL");
    }
    /* 空数组单独验证最终版的提前返回；第一版在空数组上会越界，不调用 */
    int empty_ok = (maxProfit(NULL, 0) == 0);
    printf("\n正确版通过 %d/%d，空数组=%s；第一版(原始)通过 %d/%d\n",
           pass, NCASE, empty_ok ? "OK" : "FAIL", pass_v1, NCASE);
    assert(pass == NCASE);
    assert(empty_ok);
    puts("121: all tests passed");
    return 0;
}
