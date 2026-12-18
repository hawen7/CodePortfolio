/*
 * LeetCode 283. 移动零
 * 记录日期：2026-12-18  凯文恢复 C 手感的第一道题
 *
 * 文件里保留三份实现用于对照，不要"修好"原始那份：
 *   1) moveZeroes_original  凯文提交的原始代码，原样保留（含缺陷）
 *   2) moveZeroes           快慢指针 + 末尾补零（推荐正解）
 *   3) moveZeroes_swap      快慢指针 + 一次遍历交换
 *
 * 编译：gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/283_move_zeroes.c -o 283
 * 或用目录 Makefile：make test
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* ---------------- 1. 原始提交（原样保留） ---------------- */
void moveZeroes_original(int* nums, int numsSize) {
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] == 0) {
            for (int j = i; j < numsSize - 1; j++) {
                nums[j] = nums[j + 1];
            }
            nums[numsSize - 1] = 0;
        }
    }
}
/*
 * 缺陷分析：
 *   a) 正确性：前移后 i 仍自增，新搬到 i 位的元素不再被检查。
 *      输入 [0,0,1]：
 *        i=0 命中 0 -> 前移得 [0,1,0]，末尾补 0
 *        i=1 此时 nums[1]=1，跳过
 *        i=2 nums[2]=0，内层不执行，末尾补 0
 *      输出 [0,1,0]，期望 [1,0,0]  -> 连续 0 漏处理
 *      根因是循环不变式没定义清楚，不是语法错误。
 *   b) 复杂度：O(n^2)。n=1e5 时约 1e10 次赋值，力扣与机考都会超时。
 *   c) 写对的地方（客观保留）：原地 O(1) 额外空间、没开辅助数组；
 *      j < numsSize-1 的边界正确，nums[j+1] 最大下标 numsSize-1，无越界；
 *      官方示例 [0,1,0,3,12] 能过，所以随便自测很容易漏掉这个 bug。
 *      这正是 OD 机考"按用例通过率给分"最容易吃亏的地方：样例过了，边界挂了。
 */

/* ---------------- 2. 正解一：快慢指针，覆盖非零再补零 ---------------- */
/* k = 下一个非零元素应该落到的位置；i 只负责扫描，永不回退 */
void moveZeroes(int* nums, int numsSize) {
    int k = 0;
    for (int i = 0; i < numsSize; ++i)
        if (nums[i] != 0) nums[k++] = nums[i];
    while (k < numsSize) nums[k++] = 0;
}

/* ---------------- 3. 正解二：快慢指针，一次遍历交换 ---------------- */
/* i == k 时是自交换，无害；省掉第二次补零循环，且保持非零元素相对顺序 */
void moveZeroes_swap(int* nums, int numsSize) {
    int k = 0;
    for (int i = 0; i < numsSize; ++i) {
        if (nums[i] != 0) {
            int t = nums[k];
            nums[k++] = nums[i];
            nums[i] = t;
        }
    }
}

/* ---------------- 自测 ---------------- */
typedef void (*fn_t)(int*, int);

static void run(fn_t f, const int* in, int n, int* out) {
    memcpy(out, in, (size_t)n * sizeof(int));
    f(out, n);
}

static void print_arr(const int* a, int n) {
    printf("[");
    for (int i = 0; i < n; ++i) printf("%s%d", i ? "," : "", a[i]);
    printf("]");
}

static int eq(const int* a, const int* b, int n) {
    for (int i = 0; i < n; ++i) if (a[i] != b[i]) return 0;
    return 1;
}

typedef struct { int in[8]; int n; int want[8]; const char* label; } tc_t;

static const tc_t CASES[] = {
    {{0,1,0,3,12}, 5, {1,3,12,0,0},   "官方示例"},
    {{0,0,1},       3, {1,0,0},        "连续 0（原始实现翻车）"},
    {{0,0,0},       3, {0,0,0},        "全 0"},
    {{1,2,3},       3, {1,2,3},        "无 0"},
    {{0},           1, {0},            "单元素 0"},
    {{1},           1, {1},            "单元素非零"},
    {{1,0,0,2,0,3},6,{1,2,3,0,0,0},  "多段连续 0"},
    {{0},           0, {0},            "空数组"},
};
#define NCASE (int)(sizeof(CASES) / sizeof(CASES[0]))

int main(void) {
    int buf[8];
    fn_t good[] = {moveZeroes, moveZeroes_swap};
    const char* names[] = {"moveZeroes(覆盖补零)", "moveZeroes_swap(一次交换)"};

    printf("== 正解自测 ==\n");
    for (int g = 0; g < 2; ++g) {
        for (int c = 0; c < NCASE; ++c) {
            run(good[g], CASES[c].in, CASES[c].n, buf);
            assert(eq(buf, CASES[c].want, CASES[c].n));
        }
        printf("  %-30s %d/%d 用例通过\n", names[g], NCASE, NCASE);
    }

    printf("\n== 原始实现对照（预期在连续 0 上失败）==\n");
    int fail = 0;
    for (int c = 0; c < NCASE; ++c) {
        run(moveZeroes_original, CASES[c].in, CASES[c].n, buf);
        int ok = eq(buf, CASES[c].want, CASES[c].n);
        if (!ok) ++fail;
        printf("  %-28s in=", CASES[c].label);
        print_arr(CASES[c].in, CASES[c].n);
        printf(" out=");  print_arr(buf, CASES[c].n);
        printf(" want="); print_arr(CASES[c].want, CASES[c].n);
        printf("  %s\n", ok ? "OK" : "FAIL");
    }
    printf("\n原始实现失败用例数: %d / %d\n", fail, NCASE);
    assert(fail > 0);  /* 原始实现确实存在缺陷，用作回归对照 */
    printf("283: all checks done\n");
    return 0;
}
