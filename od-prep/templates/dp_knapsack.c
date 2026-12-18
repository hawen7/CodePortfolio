/* DP 母题模板：0-1 背包、完全背包、二维 DP 最小路径和
 * 判断口诀：有限资源 + 选或不选 + 最大化/最小化 -> 背包；
 * 数据规模 n<=2000 且求最值时优先想二维 DP，别写 DFS（超时+炸内存）。 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static int max2(int a, int b) { return a > b ? a : b; }
static int min2(int a, int b) { return a < b ? a : b; }

/* 0-1 背包：容量 cap，重量 w、价值 v，每件最多一次，滚动数组 O(cap) 空间 */
int knapsack01(const int *w, const int *v, int n, int cap)
{
    if (!w || !v || n <= 0 || cap < 0) return 0;
    int *dp = (int*)calloc((size_t)cap + 1, sizeof(int));
    for (int i = 0; i < n; ++i)
        for (int j = cap; j >= w[i]; --j)          /* 倒序保证每件只用一次 */
            dp[j] = max2(dp[j], dp[j - w[i]] + v[i]);
    int ans = dp[cap]; free(dp); return ans;
}

/* 完全背包：每件可无限取，正序遍历 */
int knapsack_full(const int *w, const int *v, int n, int cap)
{
    if (!w || !v || n <= 0 || cap < 0) return 0;
    int *dp = (int*)calloc((size_t)cap + 1, sizeof(int));
    for (int i = 0; i < n; ++i)
        for (int j = w[i]; j <= cap; ++j)
            dp[j] = max2(dp[j], dp[j - w[i]] + v[i]);
    int ans = dp[cap]; free(dp); return ans;
}

/* 二维 DP：网格最小路径和（只能右/下） */
int min_path_sum(const int *grid, int rows, int cols)
{
    if (!grid || rows <= 0 || cols <= 0) return 0;
    int *dp = (int*)malloc((size_t)cols * sizeof(int));
    dp[0] = grid[0];
    for (int j = 1; j < cols; ++j) dp[j] = dp[j - 1] + grid[j];
    for (int i = 1; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            dp[j] = (j == 0 ? dp[0] : min2(dp[j], dp[j - 1])) + grid[i * cols + j];
    int ans = dp[cols - 1]; free(dp); return ans;
}

int main(void)
{
    int w[] = {2,3,4,5}, v[] = {3,4,5,6};
    assert(knapsack01(w, v, 4, 5) == 7);       /* w2+v3 与 w3+v4 */
    assert(knapsack_full(w, v, 4, 5) == 7);
    assert(knapsack01(NULL, NULL, 0, 5) == 0);
    int g[] = {1,3,1,
               1,5,1,
               4,2,1};
    assert(min_path_sum(g, 3, 3) == 7);
    assert(min_path_sum(NULL, 0, 0) == 0);
    printf("dp_knapsack: all tests passed\n");
    return 0;
}
