/* 滑动窗口母题模板（核心代码模式 + C）
 * 1) longest_unique: 最长无重复字符子串长度
 * 2) longest_stable: 最多 k 次修正后最长连续相同字符段（固定目标枚举 + 双指针）
 * 机考变体：字符集固定时优先枚举目标，代码分支少、不易写错。 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

int longest_unique(const char *s)
{
    if (!s) return 0;
    int last[256];
    for (int i = 0; i < 256; ++i) last[i] = -1;
    int left = 0, best = 0;
    for (int right = 0; s[right]; ++right) {
        unsigned char c = (unsigned char)s[right];
        if (last[c] >= left) left = last[c] + 1;   /* 窗口内重复，左边界跳到重复位之后 */
        last[c] = right;
        if (right - left + 1 > best) best = right - left + 1;
    }
    return best;
}

int longest_stable(const char *s, int k)
{
    if (!s) return 0;
    int best = 0;
    for (char target = 'A'; target <= 'F'; ++target) {  /* 枚举 6 种目标状态，O(6n) */
        int left = 0, changes = 0;
        for (int right = 0; ; ++right) {
            if (s[right] && s[right] != target) ++changes;
            while (changes > k) {
                if (s[left] != target) --changes;
                ++left;
            }
            int len = right - left + (s[right] ? 1 : 0);
            if (len > best) best = len;
            if (!s[right]) break;
        }
    }
    return best;
}

int main(void)
{
    assert(longest_unique("abcabcbb") == 3);
    assert(longest_unique("bbbbb") == 1);
    assert(longest_unique("pwwkew") == 3);
    assert(longest_unique("") == 0);
    assert(longest_unique("dvdf") == 3);
    assert(longest_stable("ABAB", 2) == 4);
    assert(longest_stable("ABCDE", 1) == 2);
    assert(longest_stable("BBBBBCBBBB", 2) == 10);
    printf("sliding_window: all tests passed\n");
    return 0;
}
