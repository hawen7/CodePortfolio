/*
 * 双指针母题模板（核心代码模式）
 *
 * 对应 leetcode/题单.md 阶段 0：283 / 27 / 26 / 80 / 88 / 344，
 * 以及阶段 1 的 125、167 等对撞双指针题。
 *
 * 三种指针形态，别混：
 *   1) 快慢指针（同向）：k 是「下一个有效元素的落点」，i 只扫描、永不回退；
 *      删除/前移后不需要回退索引，这是 283 连续 0 漏检的根治写法。
 *   2) 逆向双指针（从后往前）：原地归并，避免覆盖尚未处理的元素（88）。
 *   3) 对撞双指针（两端向中间）：利用有序性或对称性（344、167、125）。
 *
 * 编译：gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude \
 *          templates/two_pointers.c src/od_util.c -o two_pointers
 * 或 make test。本文件的 main() 只是本机自测，考场删掉即可搬用函数。
 */
#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

/* ---- 1. 快慢指针：同向 ---- */

/* 283 移动零：非零元素前移，尾部补零，返回非零元素个数 */
int compact_nonzero(int *a, int n)
{
    int k = 0;
    for (int i = 0; i < n; ++i)
        if (a[i] != 0) a[k++] = a[i];
    for (int i = k; i < n; ++i) a[i] = 0;
    return k;
}

/* 27 移除元素：返回新长度，尾部内容不保证 */
int remove_element(int *a, int n, int val)
{
    int k = 0;
    for (int i = 0; i < n; ++i)
        if (a[i] != val) a[k++] = a[i];
    return k;
}

/* 26 删除有序数组中的重复项：与刚写入的最后一个比较 */
int remove_duplicates(int *a, int n)
{
    if (n == 0) return 0;
    int k = 1;
    for (int i = 1; i < n; ++i)
        if (a[i] != a[k - 1]) a[k++] = a[i];
    return k;
}

/* 80 推广：有序数组每个元素最多保留 k 个（k>=1）
 * 与 a[w-k] 比较而不是上一个写入值，天然允许连续 k 个相同 */
int remove_duplicates_k(int *a, int n, int k)
{
    if (n == 0 || k < 1) return 0;
    int w = 0;
    for (int i = 0; i < n; ++i)
        if (w < k || a[i] != a[w - k]) a[w++] = a[i];
    return w;
}

/* ---- 2. 逆向双指针：从后往前 ---- */

/* 88 合并两个有序数组：a 容量至少 m+n，b 长度 n；结果落在 a */
void merge_sorted(int *a, int m, const int *b, int n)
{
    int i = m - 1, j = n - 1, p = m + n - 1;
    while (j >= 0) {
        if (i >= 0 && a[i] > b[j]) a[p--] = a[i--];
        else                       a[p--] = b[j--];
    }
    /* b 用尽即结束；a 中剩余元素本来就在正确位置，无需再搬 */
}

/* ---- 3. 对撞双指针：两端向中间 ---- */

/* 344 反转字符串 */
void reverse_range(char *s, int n)
{
    for (int l = 0, r = n - 1; l < r; ++l, --r) {
        char t = s[l]; s[l] = s[r]; s[r] = t;
    }
}

/* 167 有序数组两数之和：返回 1 并在 out[0]/out[1] 写 0-based 下标
 * 用 long long 求和，避免 int 溢出（与 od_util 的溢出安全比较器同一口径） */
int two_sum_sorted(const int *a, int n, int target, int *out)
{
    int l = 0, r = n - 1;
    while (l < r) {
        long long s = (long long)a[l] + a[r];
        if (s == target) { out[0] = l; out[1] = r; return 1; }
        if (s < target) ++l; else --r;
    }
    return 0;
}

/* 125 验证回文串：跳过非字母数字，大小写不敏感
 * tolower 的参数先转 unsigned char，避免负值 UB */
int is_palindrome_alnum(const char *s)
{
    int l = 0, r = 0;
    while (s[r]) ++r;
    --r;
    while (l < r) {
        while (l < r && !isalnum((unsigned char)s[l])) ++l;
        while (l < r && !isalnum((unsigned char)s[r])) --r;
        if (tolower((unsigned char)s[l]) != tolower((unsigned char)s[r])) return 0;
        ++l; --r;
    }
    return 1;
}

/* ---- 自测 ---- */
static void expect_arr(const int *a, const int *want, int n, const char *name)
{
    for (int i = 0; i < n; ++i) assert(a[i] == want[i]);
    printf("  OK  %s\n", name);
}

int main(void)
{
    int a[16];

    /* 283：官方示例、连续 0、全 0、无 0、空数组 */
    int c1[] = {0,1,0,3,12};  int w1[] = {1,3,12,0,0};
    int c2[] = {0,0,1};       int w2[] = {1,0,0};
    int c3[] = {0,0,0};       int w3[] = {0,0,0};
    int c4[] = {1,2,3};       int w4[] = {1,2,3};
    assert(compact_nonzero(c1,5) == 3); expect_arr(c1,w1,5,"283 官方示例");
    assert(compact_nonzero(c2,3) == 1); expect_arr(c2,w2,3,"283 连续 0（283 原始实现的翻车用例）");
    assert(compact_nonzero(c3,3) == 0); expect_arr(c3,w3,3,"283 全 0");
    assert(compact_nonzero(c4,3) == 3); expect_arr(c4,w4,3,"283 无 0");
    assert(compact_nonzero(a,0) == 0);

    /* 27：连续待删值、无待删值、空数组 */
    int c5[] = {3,2,2,3};     int w5[] = {2,2};
    int c6[] = {0,1,2,2,3,0,4,2}; int w6[] = {0,1,3,0,4};
    assert(remove_element(c5,4,3) == 2); expect_arr(c5,w5,2,"27 连续待删值");
    assert(remove_element(c6,8,2) == 5); expect_arr(c6,w6,5,"27 多段待删值");
    assert(remove_element(a,0,1) == 0);

    /* 26：有序含重复、无重复、空数组 */
    int c7[] = {1,1,2,2,2,3}; int w7[] = {1,2,3};
    int c8[] = {1,2,3};       int w8[] = {1,2,3};
    assert(remove_duplicates(c7,6) == 3); expect_arr(c7,w7,3,"26 有序含重复");
    assert(remove_duplicates(c8,3) == 3); expect_arr(c8,w8,3,"26 无重复");
    assert(remove_duplicates(a,0) == 0);

    /* 80：最多保留 2 个 / 1 个 / 3 个 */
    int c9[]  = {1,1,1,2,2,3};  int w9[]  = {1,1,2,2,3};
    int c10[] = {1,1,1,2,2,3};  int w10[] = {1,2,3};
    assert(remove_duplicates_k(c9,6,2) == 5);  expect_arr(c9,w9,5,"80 保留 2 个");
    assert(remove_duplicates_k(c10,6,1) == 3); expect_arr(c10,w10,3,"80 保留 1 个等价于 26");

    /* 88：正常归并、b 为空、a 为空 */
    int c11[8] = {1,2,3,0,0,0,0,0}; int b11[] = {2,4,5};
    int w11[]  = {1,2,2,3,4,5};
    merge_sorted(c11,3,b11,3); expect_arr(c11,w11,6,"88 从后往前归并");
    assert(c11[6] == 0 && c11[7] == 0);

    /* 344：奇长、偶长、空串 */
    char s1[] = "hello"; char s2[] = "abcd";
    reverse_range(s1,5); assert(strcmp(s1,"olleh") == 0);
    reverse_range(s2,4); assert(s2[0]=='d' && s2[3]=='a');
    reverse_range(s2,0);

    /* 167：命中、不命中、重复元素 */
    int c12[] = {2,7,11,15}; int out[2];
    assert(two_sum_sorted(c12,4,9,out) && out[0]==0 && out[1]==1);
    assert(!two_sum_sorted(c12,4,100,out));
    assert(!two_sum_sorted(a,0,9,out));

    /* 125：含空格标点、空串、非回文 */
    assert(is_palindrome_alnum("A man, a plan, a canal: Panama"));
    assert(is_palindrome_alnum(""));
    assert(!is_palindrome_alnum("race a car"));

    printf("two_pointers: all tests passed\n");
    return 0;
}
