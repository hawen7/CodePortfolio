/* 区间合并 + 核心代码模式二维数组返回接口
 * 机考坑点：必须填 *returnSize 和 (*returnColumnSizes)[i]，漏一个直接 0 分。 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static int cmp_interval(const void *a, const void *b)
{
    const int *x = *(const int *const *)a;
    const int *y = *(const int *const *)b;
    if (x[0] != y[0]) return (x[0] > y[0]) - (x[0] < y[0]);
    return (x[1] > y[1]) - (x[1] < y[1]);
}

int **merge_intervals(int **intervals, int n, int *returnSize, int **returnColumnSizes)
{
    *returnSize = 0;
    *returnColumnSizes = NULL;
    if (!intervals || n <= 0) return NULL;

    /* 复制一份再排序，不改题目给的输入 */
    int **sorted = (int**)malloc((size_t)n * sizeof(int*));
    for (int i = 0; i < n; ++i) {
        sorted[i] = (int*)malloc(2 * sizeof(int));
        sorted[i][0] = intervals[i][0]; sorted[i][1] = intervals[i][1];
    }
    qsort(sorted, (size_t)n, sizeof(int*), cmp_interval);

    int **res = (int**)malloc((size_t)n * sizeof(int*));
    int *cols = (int*)malloc((size_t)n * sizeof(int));
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (cnt > 0 && sorted[i][0] <= res[cnt - 1][1]) {
            if (sorted[i][1] > res[cnt - 1][1]) res[cnt - 1][1] = sorted[i][1];
        } else {
            res[cnt] = (int*)malloc(2 * sizeof(int));
            res[cnt][0] = sorted[i][0]; res[cnt][1] = sorted[i][1];
            cols[cnt] = 2;
            ++cnt;
        }
        free(sorted[i]);
    }
    free(sorted);
    *returnSize = cnt;
    *returnColumnSizes = cols;
    return res;
}

static void free_result(int **res, int *cols, int n)
{
    for (int i = 0; i < n; ++i) free(res[i]);
    free(res); free(cols);
}

int main(void)
{
    int a[4][2] = {{1,3},{2,6},{8,10},{15,18}};
    int *rows[4];
    for (int i = 0; i < 4; ++i) rows[i] = a[i];
    int n = 0, *cols = NULL;
    int **r = merge_intervals(rows, 4, &n, &cols);
    assert(n == 3);
    assert(r[0][0]==1 && r[0][1]==6);
    assert(r[1][0]==8 && r[1][1]==10);
    assert(r[2][0]==15 && r[2][1]==18);
    for (int i = 0; i < n; ++i) assert(cols[i] == 2);
    free_result(r, cols, n);

    r = merge_intervals(NULL, 0, &n, &cols);
    assert(n == 0 && r == NULL && cols == NULL);

    int b[3][2] = {{1,4},{4,5},{2,3}};
    int *rows2[3];
    for (int i = 0; i < 3; ++i) rows2[i] = b[i];
    r = merge_intervals(rows2, 3, &n, &cols);
    assert(n == 1 && r[0][0] == 1 && r[0][1] == 5);
    free_result(r, cols, n);
    printf("interval_merge: all tests passed\n");
    return 0;
}
