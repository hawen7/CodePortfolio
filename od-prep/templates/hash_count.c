/* 哈希统计母题（核心代码模式 + C）
 * 1) two_sum: 值->下标哈希，练 *returnSize 接口
 * 2) first_unique / count_distinct / majority: 频次统计三类问法 */
#include "od_util.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int *two_sum(int *nums, int numsLen, int target, int *returnSize)
{
    *returnSize = 0;
    if (!nums || numsLen < 2) return NULL;
    imap m; imap_init(&m);
    for (int i = 0; i < numsLen; ++i) {
        int j = 0;
        if (imap_get(&m, target - nums[i], &j)) {
            int *r = (int*)malloc(2 * sizeof(int));
            r[0] = j; r[1] = i;               /* 0-based 下标，按题目约定调整 */
            *returnSize = 2;
            imap_free(&m);
            return r;
        }
        if (!imap_get(&m, nums[i], &j)) imap_put(&m, nums[i], i);  /* 只存首次出现 */
    }
    imap_free(&m);
    return NULL;
}

int first_unique(const int *a, int n)
{
    if (!a || n <= 0) return -1;
    imap m; imap_init(&m);
    for (int i = 0; i < n; ++i) { int c = 0; imap_get(&m, a[i], &c); imap_put(&m, a[i], c + 1); }
    int ans = -1;
    for (int i = 0; i < n; ++i) { int c = 0; imap_get(&m, a[i], &c); if (c == 1) { ans = i; break; } }
    imap_free(&m);
    return ans;
}

int count_distinct(const int *a, int n)
{
    if (!a || n <= 0) return 0;
    imap m; imap_init(&m);
    for (int i = 0; i < n; ++i) imap_put(&m, a[i], 1);
    int c = imap_count(&m);
    imap_free(&m);
    return c;
}

int majority(const int *a, int n)
{
    if (!a || n <= 0) return 0;   /* 0 表示不存在（题目数据为正数时安全） */
    imap m; imap_init(&m);
    for (int i = 0; i < n; ++i) { int c = 0; imap_get(&m, a[i], &c); imap_put(&m, a[i], c + 1); }
    int ans = 0;
    for (int i = 0; i < n; ++i) { int c = 0; imap_get(&m, a[i], &c); if (c > n / 2) { ans = a[i]; break; } }
    imap_free(&m);
    return ans;
}

int main(void)
{
    int a[] = {2, 7, 11, 15};
    int n = 0;
    int *r = two_sum(a, 4, 9, &n);
    assert(n == 2 && r[0] == 0 && r[1] == 1); free(r);
    int b[] = {-3, 4, 3, 90};
    r = two_sum(b, 4, 0, &n);
    assert(n == 2 && r[0] == 0 && r[1] == 2); free(r);   /* 负数键 */
    r = two_sum(a, 4, 100, &n);
    assert(n == 0 && r == NULL);

    int c[] = {4, 5, 4, 6, 6, 7};
    assert(first_unique(c, 6) == 1);
    assert(count_distinct(c, 6) == 4);
    assert(first_unique(c, 0) == -1);
    int d[] = {2, 2, 1, 1, 1, 2, 2};
    assert(majority(d, 7) == 2);
    assert(majority(c, 6) == 0);
    printf("hash_count: all tests passed\n");
    return 0;
}
