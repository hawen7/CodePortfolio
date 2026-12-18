/* 二分答案 + 固定目标枚举双指针
 * 典型问法：「最小化最大值」/「最大化最小值」/「至多 k 次操作下的最优值」。
 * 判定函数 check(x) 必须单调：x 可行则更大的 x 也可行（或反之）。 */
#include <assert.h>
#include <stdio.h>

/* 把长度 n 的木材切成至少 k 段，求能得到的最大等长段长；不可行返回 0 */
int max_segment(const int *len, int n, int k)
{
    if (!len || n <= 0 || k <= 0) return 0;
    int hi = 0;
    for (int i = 0; i < n; ++i) if (len[i] > hi) hi = len[i];
    int lo = 1, ans = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        long long cnt = 0;
        for (int i = 0; i < n; ++i) cnt += len[i] / mid;
        if (cnt >= k) { ans = mid; lo = mid + 1; }   /* 可行，尝试更长 */
        else hi = mid - 1;
    }
    return ans;
}

/* 最多 k 次修正下最长连续相同字符段（固定目标 + 双指针，O(6n)） */
int longest_stable(const char *s, int k)
{
    if (!s || k < 0) return 0;
    int best = 0;
    for (char target = 'A'; target <= 'F'; ++target) {
        int left = 0, changes = 0;
        for (int right = 0; ; ++right) {
            if (s[right] && s[right] != target) ++changes;
            while (changes > k) { if (s[left] != target) --changes; ++left; }
            int cur = right - left + (s[right] ? 1 : 0);
            if (cur > best) best = cur;
            if (!s[right]) break;
        }
    }
    return best;
}

int main(void)
{
    int a[] = {5, 8, 3};
    assert(max_segment(a, 3, 3) == 4);       /* 长 4：1+2+0=3 段；长 5 只有 2 段 */
    assert(max_segment(a, 3, 6) == 2);
    assert(max_segment(a, 3, 100) == 0);
    assert(max_segment(NULL, 0, 1) == 0);
    assert(longest_stable("ABAB", 2) == 4);
    assert(longest_stable("ABCDE", 1) == 2);
    printf("binary_answer: all tests passed\n");
    return 0;
}
