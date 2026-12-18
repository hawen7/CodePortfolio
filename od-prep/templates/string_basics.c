/* 字符串处理母题（核心代码模式 + C）
 * 1) decompress_check: 校验压缩串合法性并解压（OD 高频真题改编）
 * 2) hex_frame_parse : 十六进制协议帧解析
 * 3) count_tokens    : 分割后统计 token 数
 * 压缩规则：仅数字与小写字母；超过 2 个连续相同字符须写成"数字+字母"且数字>=3。 */
#include "od_util.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char c; int len; } seg_t;

int decompress_check(const char *s, char *out, size_t out_cap)
{
    if (!s || !out || out_cap == 0) return 0;
    seg_t segs[256];
    int nseg = 0;
    size_t olen = 0;
    const char *p = s;
    while (*p) {
        char c;
        int len;
        if (*p >= '0' && *p <= '9') {
            long num = 0;
            while (*p >= '0' && *p <= '9') { num = num * 10 + (*p - '0'); ++p; }
            if (num < 3 || num > 100000) return 0;   /* 数字<=2 属压缩不完全；防超大 */
            if (*p < 'a' || *p > 'z') return 0;       /* 数字后必须紧跟小写字母 */
            c = *p++; len = (int)num;
        } else if (*p >= 'a' && *p <= 'z') {
            c = *p++; len = 1;
        } else {
            return 0;                                  /* 数字和小写字母之外的字符 */
        }
        if (nseg > 0 && segs[nseg - 1].c == c &&
            (long)segs[nseg - 1].len + len >= 3) return 0;  /* 本应合并成一个压缩段 */
        if (nseg < 256) { segs[nseg].c = c; segs[nseg].len = len; ++nseg; }
        if (olen + (size_t)len + 1 > out_cap) return 0;
        for (int i = 0; i < len; ++i) out[olen++] = c;
    }
    out[olen] = '\0';
    return 1;
}

/* "AA 55 03 01" -> bytes，返回字节数；非法返回 -1 */
int hex_frame_parse(const char *s, unsigned char *bytes, int cap)
{
    if (!s || !bytes) return -1;
    int n = 0;
    char **tok = od_split(s, " ,", &n);
    if (!tok) return 0;
    for (int i = 0; i < n; ++i) {
        if (i >= cap) { od_split_free(tok, n); return -1; }
        char *end = NULL;
        long v = strtol(tok[i], &end, 16);
        if (end == tok[i] || *end != '\0' || v < 0 || v > 255) {
            od_split_free(tok, n); return -1;
        }
        bytes[i] = (unsigned char)v;
    }
    od_split_free(tok, n);
    return n;
}

int count_tokens(const char *s, const char *delim)
{
    int n = 0;
    char **tok = od_split(s, delim, &n);
    od_split_free(tok, n);
    return n;
}

int main(void)
{
    char out[256];
    assert(decompress_check("3dfcc", out, sizeof(out)) && strcmp(out, "dddfcc") == 0);
    assert(decompress_check("abc", out, sizeof(out)) && strcmp(out, "abc") == 0);
    assert(decompress_check("cc", out, sizeof(out)) && strcmp(out, "cc") == 0);
    assert(decompress_check("12a", out, sizeof(out)) && strlen(out) == 12);
    assert(!decompress_check("2ab", out, sizeof(out)));    /* 数字<=2 */
    assert(!decompress_check("3aa", out, sizeof(out)));    /* 压缩不完全 */
    assert(!decompress_check("a3a", out, sizeof(out)));    /* 压缩不完全 */
    assert(!decompress_check("3A", out, sizeof(out)));     /* 非法字符 */
    assert(!decompress_check("3", out, sizeof(out)));      /* 数字后无字母 */
    assert(decompress_check("", out, sizeof(out)) && out[0] == '\0');  /* 空串输出空串 */

    unsigned char b[16];
    int n = hex_frame_parse("AA 55 03 01 02 03 8C 4B", b, 16);
    assert(n == 8 && b[0] == 0xAA && b[6] == 0x8C && b[7] == 0x4B);
    assert(hex_frame_parse("AA,55", b, 16) == 2);
    assert(hex_frame_parse("GG", b, 16) == -1);
    assert(hex_frame_parse("", b, 16) == 0);

    assert(count_tokens("a,b,,c,", " ,") == 3);
    assert(count_tokens("", ",") == 0);
    printf("string_basics: all tests passed\n");
    return 0;
}
