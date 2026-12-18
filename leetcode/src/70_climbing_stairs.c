/*
 * 70. 爬楼梯
 * 日期：2026-12-18
 * 完成方式：自己先写 n+1 的伪递推版（错误，只在 n<=4 碰巧成立）；
 *          参考答案后一次写出滚动变量版（正确）。
 *          两版原始代码原样保留，第一版改名参与回归对照，不在此处修好。
 * 记录见 leetcode/刷题记录.md #016；能力画像见 leetcode/能力画像.md。
 */
#include <assert.h>
#include <stdio.h>

/* ================= 凯文第一版（自己写，错误，改名作回归对照） =================
 * 思路：把 n<4 当基线，其余情况返回 n+1。
 * Bug（问题建模）：n+1 不是“走法数”的递推关系。
 * 正确的递推是 f(n)=f(n-1)+f(n-2)：最后一步可能从 n-1 或 n-2 上来，
 * 两类走法互不重复且覆盖全部情况。
 * 巧合：n=1/2/3/4 时 n+1 分别等于 2/3/5，与真实答案一致，
 * 所以只测前四级台阶会误以为它是对的；n=5 起暴露（第一版 6，正确 8）。
 */
int climbStairs_v1(int n) {
if (n < 4) {
return n;
}
else return n + 1;
}

/* ================= 凯文最终版（参考答案后写出，正确，原样保留） =================
 * dp[i] = dp[i-1] + dp[i-2]，dp[1]=1，dp[2]=2。
 * prev2/prev1/cur 是长度为 3 的滚动数组，空间从 O(n) 压到 O(1)。
 */
int climbStairs(int n) {
if (n <= 2) {
return n;
}
int prev1 = 2;
int prev2 = 1;
int cur = 0;
for (int i = 3; i <= n; i++) {
cur = prev1 + prev2;
prev2 = prev1;
prev1 = cur;
}
return prev1;
}

/* ================= 以下自测无需修改 ================= */
#define MAX_N 45

/* 独立参考：直接按定义递推，不用滚动变量，验证状态压缩前后一致。 */
static int reference_dp(int n) {
    int dp[MAX_N + 1];
    dp[0] = 1;
    if (n >= 1) dp[1] = 1;
    if (n >= 2) dp[2] = 2;
    for (int i = 3; i <= n; ++i) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

/* 小规模暴力参考：枚举每一步走 1 级还是 2 级，独立验证递推模型本身。 */
static int brute_ways(int n) {
    if (n == 0) return 1;
    if (n < 0) return 0;
    return brute_ways(n - 1) + brute_ways(n - 2);
}

int main(void) {
    int pass = 0;
    int pass_v1 = 0;
    int pass_brute = 0;
    for (int n = 1; n <= MAX_N; ++n) {
        int got = climbStairs(n);
        int got_v1 = climbStairs_v1(n);
        int want = reference_dp(n);
        int ok = got == want;
        int brute_ok = 1;
        pass += ok;
        pass_v1 += got_v1 == want;
        if (n <= 20) {
            brute_ok = want == brute_ways(n);
            pass_brute += brute_ok;
        }
        printf("n=%2d want=%d  final=%d %-4s  v1=%d %s%s\n",
               n, want, got, ok ? "OK" : "FAIL", got_v1,
               got_v1 == want ? "OK" : "FAIL",
               n <= 20 ? (brute_ok ? "  brute=OK" : "  brute=FAIL") : "");
        assert(ok);
        assert(brute_ok);
    }
    assert(climbStairs(5) == 8);
    assert(climbStairs(10) == 89);
    assert(climbStairs(45) == 1836311903);
    printf("\n正确版通过 %d/%d，滚动DP与暴力1..20对照 %d/20；第一版(原始)通过 %d/%d\n",
           pass, MAX_N, pass_brute, pass_v1, MAX_N);
    puts("70: all tests passed");
    return 0;
}
