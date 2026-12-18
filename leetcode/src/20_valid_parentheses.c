/*
 * 20. 有效的括号
 * 日期：2026-12-18
 * 完成方式：自己先写计数版（第一版，思路错且残缺，无法编译，只在记录分析）；
 *          参考答案后一次写出栈版（正确）。
 * 第一版原样放 #if 0 留档；最终版原样保留，两版都不在此处修好。
 * 记录见 leetcode/刷题记录.md #014；能力画像见 leetcode/能力画像.md。
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/* ================= 凯文第一版（自己写，思路错且残缺，无法编译，原样留档） =================
 * 问题：
 * 1. 用 left 计数代替栈，无法判断括号"类型匹配"和"后开先闭"顺序——"(]" 数量相等却不合法；
 * 2. 遇到左括号只 left++ 没有 s++，指针不前进，会死循环（假设补上分号后）；
 * 3. left++ 缺分号、函数末尾 return 空，根本编译不过；
 * 4. else 分支对右括号只是 s++，完全没做配对检查。
 * 此版无法编译，放 #if 0 只作问题留档，仅在刷题记录里分析。
 */
#if 0
bool isValid_v1(char* s) {
int left = 0;
if (*s == ')' || *s == ']' || *s == '}') return false;
while (*s) {
if (*s == '(' || *s == '[' || *s == '{') {
left++
} else
s++;
}
return
}
#endif

/* ================= 凯文最终版（参考答案后写出，正确，原样保留） ================= */
bool isValid(char* s) {
int len = strlen(s);
if (len % 2 != 0) {
return false;
}
char stack[10000];
int top = -1;
for (int i = 0; i < len; i++) {
char c = s[i];
if (c == '(' || c == '[' || c == '{') {
stack[++top] = c;
}
else {
if (top == -1) {
return false;
}
char topChar = stack[top];
if ((c == ')' && topChar != '(') ||
(c == ']' && topChar != '[') ||
(c == '}' && topChar != '{')) {
return false;
}
top--;
}
}
return top == -1;
}

/* ================= 以下自测无需修改 ================= */
typedef struct {
    char s[32];
    int want;   /* bool 视作 0/1 */
} tc_t;

static tc_t CASES[] = {
    {"", 1},             /* 空串，有效 */
    {"()", 1},
    {"()[]{}", 1},       /* 力扣示例：三种都合法 */
    {"(]", 0},           /* 数量相等但类型不匹配 */
    {"([)]", 0},         /* 交叉嵌套 */
    {"{[]}", 1},         /* 正确嵌套 */
    {"(", 0},            /* 奇数长度，未闭合 */
    {")", 0},            /* 开头即右括号 */
    {"((", 0},           /* 两个左括号，未闭合 */
    {"))", 0},           /* 两个右括号 */
    {"[{()}]", 1},       /* 三层嵌套 */
    {"([]", 0},          /* 奇数长度，未闭合 */
    {"([]{}", 0},        /* 偶数长度但未闭合 */
    {"((()))", 1},       /* 多层同类嵌套 */
    {"[", 0},
    {"[]", 1},
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

int main(void) {
    int pass = 0;
    for (int c = 0; c < NCASE; ++c) {
        tc_t *tc = &CASES[c];
        int got = isValid(tc->s) ? 1 : 0;
        int ok = (got == tc->want);
        pass += ok;
        printf("  %-10s want=%d got=%d %s\n", tc->s, tc->want, got, ok ? "OK" : "FAIL");
    }
    printf("\n通过 %d/%d\n", pass, NCASE);
    assert(pass == NCASE);
    puts("20: all tests passed");
    return 0;
}
